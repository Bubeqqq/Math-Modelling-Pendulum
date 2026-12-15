module;

#include <algorithm>
#include <cstdio>
#include <span>

#include <imgui.h>

#include "vm/pendulum_vm.hpp"

export module gui.layout;

import gui.state;
import gui.run;
import utils.int;

[[nodiscard]]
static const vm::PointData* find_point(
    const std::span<const vm::PointData> points,
    const uid id
) noexcept {
    for (const auto& pt : points) {
        if (pt.id == id) {
            return &pt;
        }
    }
    return nullptr;
}

[[nodiscard]]
static const vm::LineData* find_connection(
    const std::span<const vm::LineData> connections,
    const uid id
) noexcept {
    for (const auto& conn : connections) {
        if (conn.id == id) {
            return &conn;
        }
    }
    return nullptr;
}

[[nodiscard]]
static float distance_sq_to_segment(
    const float px,
    const float py,
    const float ax,
    const float ay,
    const float bx,
    const float by
) noexcept {
    const float abx = bx - ax;
    const float aby = by - ay;
    const float len_sq = abx * abx + aby * aby;
    if (len_sq <= 0.0001f) {
        const float dx = px - ax;
        const float dy = py - ay;
        return dx * dx + dy * dy;
    }
    const float t = std::clamp(((px - ax) * abx + (py - ay) * aby) / len_sq, 0.0f, 1.0f);
    const float cx = ax + t * abx;
    const float cy = ay + t * aby;
    const float dx = px - cx;
    const float dy = py - cy;
    return dx * dx + dy * dy;
}

static void draw_point_combo(
    const char* label,
    const std::span<const vm::PointData> points,
    uid& selected_id
) {
    char preview[32] = "None";
    if (const auto* pt = find_point(points, selected_id)) {
        std::snprintf(preview, sizeof(preview), "Point #%llu", static_cast<unsigned long long>(pt->id));
    }

    if (ImGui::BeginCombo(label, preview)) {
        for (const auto& pt : points) {
            ImGui::PushID(static_cast<int>(pt.id));
            char item_label[32];
            std::snprintf(item_label, sizeof(item_label), "Point #%llu", static_cast<unsigned long long>(pt.id));
            const bool is_selected = (pt.id == selected_id);
            if (ImGui::Selectable(item_label, is_selected)) {
                selected_id = pt.id;
            }
            if (is_selected) {
                ImGui::SetItemDefaultFocus();
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
}

static void draw_controls_panel(
    vm::IPendulumViewModel& vm,
    MainWindowState& state,
    const float width,
    const float height
) {
    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
    ImGui::Begin("Controls", nullptr, flags);

    ImGui::SeparatorText("Simulation");
    ImGui::BeginDisabled(vm.is_running());
    if (ImGui::Button("Start", ImVec2(120.0f, 0.0f))) {
        vm.start();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(!vm.is_running());
    if (ImGui::Button("Stop", ImVec2(120.0f, 0.0f))) {
        vm.stop();
    }
    ImGui::EndDisabled();

    ImGui::SeparatorText("Add Point");
    ImGui::InputFloat("X", &state.new_point_x, 1.0f, 10.0f, "%.1f");
    ImGui::InputFloat("Y", &state.new_point_y, 1.0f, 10.0f, "%.1f");
    if (ImGui::Button("Add Point", ImVec2(-FLT_MIN, 0.0f))) {
        const uid id = vm.add_point(state.new_point_x, state.new_point_y);
        vm.select_point(id);
    }
    ImGui::Checkbox("Add point on canvas click", &state.add_point_on_click);

    ImGui::SeparatorText("Add Connection");
    const auto points = vm.points();
    draw_point_combo("From", points, state.connect_from_id);
    draw_point_combo("To", points, state.connect_to_id);
    const bool can_connect =
        state.connect_from_id != 0 &&
        state.connect_to_id != 0 &&
        state.connect_from_id != state.connect_to_id &&
        find_point(points, state.connect_from_id) != nullptr &&
        find_point(points, state.connect_to_id) != nullptr;

    ImGui::BeginDisabled(!can_connect);
    if (ImGui::Button("Add Connection", ImVec2(-FLT_MIN, 0.0f))) {
        const uid id = vm.add_connection(state.connect_from_id, state.connect_to_id);
        vm.select_connection(id);
    }
    ImGui::EndDisabled();

    if (const auto sel_pt_id = vm.selected_point_id()) {
        if (const auto* pt = find_point(points, *sel_pt_id)) {
            ImGui::SeparatorText("Selected Point");
            ImGui::Text("ID: %llu", static_cast<unsigned long long>(pt->id));
            float coords[2] = {pt->x, pt->y};
            if (ImGui::DragFloat2("Coords", coords, 1.0f)) {
                vm.set_point_position(pt->id, coords[0], coords[1]);
            }
            if (ImGui::Button("Delete Point", ImVec2(-FLT_MIN, 0.0f))) {
                vm.remove_point(pt->id);
            }
        }
    }

    if (const auto sel_conn_id = vm.selected_connection_id()) {
        if (const auto* conn = find_connection(vm.connections(), *sel_conn_id)) {
            ImGui::SeparatorText("Selected Connection");
            ImGui::Text("ID: %llu", static_cast<unsigned long long>(conn->id));
            ImGui::Text(
                "Points: #%llu -> #%llu",
                static_cast<unsigned long long>(conn->point_a_id),
                static_cast<unsigned long long>(conn->point_b_id)
            );
            if (ImGui::Button("Delete Connection", ImVec2(-FLT_MIN, 0.0f))) {
                vm.remove_connection(conn->id);
            }
        }
    }

    ImGui::End();
}

static void draw_pendulum_canvas(
    vm::IPendulumViewModel& vm,
    MainWindowState& state,
    const float x_offset,
    const float width,
    const float height
) {
    constexpr ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse;

    ImGui::SetNextWindowPos(ImVec2(x_offset, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
    ImGui::Begin("Pendulum", nullptr, flags);

    const ImVec2 p0 = ImGui::GetCursorScreenPos();
    const ImVec2 size = ImGui::GetContentRegionAvail();
    const ImVec2 p1{p0.x + size.x, p0.y + size.y};

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p0, p1, IM_COL32(20, 20, 24, 255));
    dl->PushClipRect(p0, p1, true);

    const auto points = vm.points();
    const auto connections = vm.connections();
    const auto sel_pt_id = vm.selected_point_id();
    const auto sel_conn_id = vm.selected_connection_id();

    for (const auto& conn : connections) {
        const auto* a = find_point(points, conn.point_a_id);
        const auto* b = find_point(points, conn.point_b_id);
        if (!a || !b) {
            continue;
        }
        const bool is_selected = sel_conn_id.has_value() && (*sel_conn_id == conn.id);
        const ImU32 color = is_selected ? IM_COL32(120, 255, 80, 255) : IM_COL32(0, 200, 0, 255);
        const float thickness = is_selected ? 4.5f : 2.5f;
        dl->AddLine(
            ImVec2(p0.x + a->x, p0.y + a->y),
            ImVec2(p0.x + b->x, p0.y + b->y),
            color,
            thickness
        );
    }

    for (const auto& pt : points) {
        constexpr float point_radius = 7.0f;
        const ImVec2 center{p0.x + pt.x, p0.y + pt.y};
        dl->AddCircleFilled(center, point_radius, IM_COL32(230, 40, 40, 255));
        if (sel_pt_id.has_value() && (*sel_pt_id == pt.id)) {
            dl->AddCircle(center, point_radius + 3.5f, IM_COL32(255, 255, 255, 255), 24, 2.0f);
        }
    }

    dl->PopClipRect();

    ImGui::InvisibleButton("pendulum_canvas", size);
    if (ImGui::IsItemHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        const ImVec2 mouse = ImGui::GetMousePos();
        const float mx = mouse.x - p0.x;
        const float my = mouse.y - p0.y;

        if (state.add_point_on_click) {
            const uid id = vm.add_point(mx, my);
            vm.select_point(id);
        } else {
            constexpr float point_hit_radius_sq = 11.0f * 11.0f;
            const vm::PointData* hit_point = nullptr;
            for (const auto& pt : points) {
                const float dx = mx - pt.x;
                const float dy = my - pt.y;
                if (dx * dx + dy * dy <= point_hit_radius_sq) {
                    hit_point = &pt;
                    break;
                }
            }

            if (hit_point) {
                vm.select_point(hit_point->id);
                state.dragging_point = true;
            } else {
                constexpr float line_hit_dist_sq = 6.0f * 6.0f;
                const vm::LineData* hit_conn = nullptr;
                for (const auto& conn : connections) {
                    const auto* a = find_point(points, conn.point_a_id);
                    const auto* b = find_point(points, conn.point_b_id);
                    if (!a || !b) {
                        continue;
                    }
                    if (distance_sq_to_segment(mx, my, a->x, a->y, b->x, b->y) <= line_hit_dist_sq) {
                        hit_conn = &conn;
                        break;
                    }
                }

                if (hit_conn) {
                    vm.select_connection(hit_conn->id);
                } else {
                    vm.clear_selection();
                }
            }
        }
    }

    if (state.dragging_point) {
        if (ImGui::IsMouseDown(ImGuiMouseButton_Left) && vm.selected_point_id().has_value()) {
            const ImVec2 mouse = ImGui::GetMousePos();
            const float mx = std::clamp(mouse.x - p0.x, 0.0f, size.x);
            const float my = std::clamp(mouse.y - p0.y, 0.0f, size.y);
            vm.set_point_position(*vm.selected_point_id(), mx, my);
        } else {
            state.dragging_point = false;
        }
    }

    ImGui::End();
}

export inline void main_window(vm::IPendulumViewModel& vm) {
    constexpr int total_width = 1000;
    constexpr int total_height = 700;
    constexpr float controls_width = 280.0f;

    MainWindowState state{};

    run_window(total_width, total_height, "Pendulum", [&] {
        vm.update(ImGui::GetIO().DeltaTime);
        draw_controls_panel(vm, state, controls_width, static_cast<float>(total_height));
        draw_pendulum_canvas(
            vm,
            state,
            controls_width,
            static_cast<float>(total_width) - controls_width,
            static_cast<float>(total_height)
        );
    });
}
