module;

#include <algorithm>
#include <string>
#include <optional>
#include <ranges>
#include <format>

#include <imgui.h>

#include "model/simulation_params.hpp"
#include "utils/macros.hpp"

export module gui.view_layout;

import model.line;
import model.point;
import model.vec2;
import model.presets;
import service.pendulum_vm;
import utils.ints;
import utils.pin;
import utils.vector_map;
import gui.camera;

export class AppViewLayout final : public PinObject {
    static constexpr double DEFAULT_D = 0.4;
    static constexpr double DEFAULT_G = 981.0;
    static constexpr double DEFAULT_POINT_RADIUS = 6.0;
    static constexpr double DEFAULT_LINE_WIDTH = 1.0;

    static constexpr float SIDEBAR_WIDTH = 300.0f;

    PendulumViewModel& view_model_;
    Camera& camera_;

    // Simulation params
    double damping_ = DEFAULT_D;
    double gravity_ = DEFAULT_G;
    double point_radius_ = DEFAULT_POINT_RADIUS;
    double line_width_ = DEFAULT_LINE_WIDTH;

    // Edition params
    bool new_point_fixed_ = false;
    bool auto_connect_ = true;
    double new_point_mass_ = 1.0;

public:
    explicit AppViewLayout(PendulumViewModel& view_model, Camera& camera)
        : view_model_(view_model), camera_(camera) {}

    void show_window() {
        const double dt = std::min(static_cast<double>(ImGui::GetIO().DeltaTime), 0.05);
        view_model_.update(dt);

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        constexpr ImGuiWindowFlags root_flags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 10.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

        if (ImGui::Begin("##PendulumAppRoot", nullptr, root_flags)) {
            render_sidebar();
            ImGui::SameLine(0.0f, 10.0f);
            render_canvas();
        }
        ImGui::End();

        ImGui::PopStyleVar(2);
    }

private:
    void apply_simulator_params() {
        const SimulatorParams params{.damping = damping_, .gravity = gravity_, .point_radius = point_radius_, .line_width = line_width_};

        view_model_.set_params(params);
    }

    void render_sidebar() {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(28, 30, 36, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);

        if (ImGui::BeginChild("##Sidebar", ImVec2(SIDEBAR_WIDTH, 0.0f), true)) {
            render_simulation_controls();
            ImGui::Spacing();
            render_parameter_controls();
            ImGui::Spacing();
            render_editor_controls();
            ImGui::Spacing();
            render_preset_menu();
            ImGui::Spacing();
            render_points_list();
            ImGui::Spacing();
            render_help_section();
        }
        ImGui::EndChild();

        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }

    void render_preset_menu() {
        if (ImGui::BeginCombo("##Presets", "Load preset...")) {
            for (const auto& preset : presets::ALL) {
                if (ImGui::Selectable(preset.name.data())) {
                    view_model_.set_frame(preset.create());
                }
            }
            ImGui::EndCombo();
        }
    }

    void render_points_list() {
        ImGui::TextDisabled("Point list");
        ImGui::Separator();
        ImGui::Spacing();

        const auto& points = view_model_.points();
        const usize selected_idx = view_model_.point_grab_idx();

        constexpr ImGuiTableFlags table_flags =
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersOuter |
            ImGuiTableFlags_BordersInnerV |
            ImGuiTableFlags_ScrollY;

        if (ImGui::BeginTable("##PointsTable", 4, table_flags, ImVec2(-1.0f, 180.0f))) {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 42.0f);
            ImGui::TableSetupColumn("X", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Y", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 46.0f);
            ImGui::TableHeadersRow();

            for (const usize p_idx : points | std::views::keys) {
                const Point& point = points[p_idx];
                const Vec2 pos = point.position();
                const bool is_selected = (p_idx == selected_idx);
                const bool is_fixed = (point.inverse_mass() == 0.0);

                ImGui::TableNextRow();
                ImGui::PushID(static_cast<int>(p_idx));

                ImGui::TableSetColumnIndex(0);
                const std::string label = std::format("#{}", p_idx);
                if (ImGui::Selectable(label.c_str(), is_selected, ImGuiSelectableFlags_SpanAllColumns)) {
                    view_model_.set_point_grab_idx(p_idx);
                    view_model_.set_line_grab_idx(NO_GRAB_IDX);
                }

                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%.1f", pos.x);

                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%.1f", pos.y);

                ImGui::TableSetColumnIndex(3);
                if (is_fixed) {
                    ImGui::TextColored(ImVec4(0.92f, 0.37f, 0.33f, 1.0f), "Fixed");
                } else {
                    ImGui::TextColored(ImVec4(0.31f, 0.69f, 1.0f, 1.0f), "Dynamic");
                }

                ImGui::PopID();
            }

            ImGui::EndTable();
        }
    }

    void render_simulation_controls() {
        ImGui::TextDisabled("SIMULATION");
        ImGui::Separator();
        ImGui::Spacing();

        const bool enabled = view_model_.enabled();
        const ImVec4 btn_color = enabled
            ? ImVec4(0.78f, 0.28f, 0.26f, 1.0f)
            : ImVec4(0.20f, 0.62f, 0.36f, 1.0f);
        const ImVec4 btn_hover = enabled
            ? ImVec4(0.86f, 0.34f, 0.32f, 1.0f)
            : ImVec4(0.25f, 0.72f, 0.42f, 1.0f);
        const ImVec4 btn_active = enabled
            ? ImVec4(0.68f, 0.22f, 0.20f, 1.0f)
            : ImVec4(0.16f, 0.52f, 0.30f, 1.0f);

        ImGui::PushStyleColor(ImGuiCol_Button, btn_color);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, btn_hover);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, btn_active);

        if (ImGui::Button(enabled ? "Pause" : "Start simulation", ImVec2(-1.0f, 38.0f))) {
            view_model_.set_enabled(!enabled);
            if (enabled) {
                view_model_.set_drag_idx(std::nullopt);
            }
        }

        ImGui::PopStyleColor(3);

        ImGui::Spacing();
        ImGui::Text("Status:");
        ImGui::SameLine();
        if (enabled) {
            ImGui::TextColored(ImVec4(0.35f, 0.85f, 0.50f, 1.0f), "Active");
        } else {
            ImGui::TextColored(ImVec4(0.95f, 0.72f, 0.30f, 1.0f), "Stopped");
        }
    }

    void render_parameter_controls() {
        ImGui::TextDisabled("SIMULATOR PARAMS");
        ImGui::Separator();
        ImGui::Spacing();

        constexpr double min_d = 0.0, max_d = 10.0;
        constexpr double min_g = -3000.0, max_g = 3000.0;
        constexpr double min_radius = 2.0, max_radius = 40.0;
        constexpr double min_line_w = 1.0, max_line_w = 15.0;

        bool changed = false;
        ImGui::PushItemWidth(-1.0f);

        ImGui::TextUnformatted("Air ressistance");
        changed |= ImGui::DragScalar(
            "##D", ImGuiDataType_Double, &damping_,
            0.01f, &min_d, &max_d, "%.3f", ImGuiSliderFlags_AlwaysClamp
        );

        ImGui::Spacing();
        ImGui::TextUnformatted("Gravity");
        changed |= ImGui::DragScalar(
            "##G", ImGuiDataType_Double, &gravity_,
            5.0f, &min_g, &max_g, "%.1f", ImGuiSliderFlags_AlwaysClamp
        );

        ImGui::Spacing();
        ImGui::TextUnformatted("Point radius");
        changed |= ImGui::DragScalar(
            "##POINT_RADIUS", ImGuiDataType_Double, &point_radius_,
            0.1f, &min_radius, &max_radius, "%.1f px", ImGuiSliderFlags_AlwaysClamp
        );

        ImGui::Spacing();
        ImGui::TextUnformatted("Line width");
        changed |= ImGui::DragScalar(
            "##LINE_WIDTH", ImGuiDataType_Double, &line_width_,
            0.1f, &min_line_w, &max_line_w, "%.1f px", ImGuiSliderFlags_AlwaysClamp
        );

        ImGui::PopItemWidth();
        ImGui::Spacing();

        if (ImGui::Button("Reset params", ImVec2(-1.0f, 0.0f))) {
            damping_ = DEFAULT_D;
            gravity_ = DEFAULT_G;
            point_radius_ = DEFAULT_POINT_RADIUS;
            line_width_ = DEFAULT_LINE_WIDTH;
            changed = true;
        }

        if (changed) {
            apply_simulator_params();
        }
    }

    void render_editor_controls() {
        ImGui::TextDisabled("Edition");
        ImGui::Separator();
        ImGui::Spacing();

        const bool enabled = view_model_.enabled();
        ImGui::BeginDisabled(enabled);

        ImGui::Checkbox("New static point", &new_point_fixed_);
        ImGui::Checkbox("Connect new point with previous", &auto_connect_);

        if (!new_point_fixed_) {
            constexpr double min_mass = 0.1, max_mass = 100.0;
            ImGui::PushItemWidth(-1.0f);
            ImGui::TextUnformatted("New point weigth");
            ImGui::DragScalar(
                "##NewPointMass", ImGuiDataType_Double, &new_point_mass_,
                0.05f, &min_mass, &max_mass, "%.2f", ImGuiSliderFlags_AlwaysClamp
            );
            ImGui::PopItemWidth();
        }

        ImGui::Spacing();

        const bool has_point = view_model_.point_grab_idx() != NO_GRAB_IDX;
        ImGui::BeginDisabled(!has_point);
        if (ImGui::Button("Delete delected point", ImVec2(-1.0f, 0.0f))) {
            view_model_.remove_point(view_model_.point_grab_idx());
        }
        ImGui::EndDisabled();

        const bool has_line = view_model_.line_grab_idx() != NO_GRAB_IDX;
        ImGui::BeginDisabled(!has_line);
        if (ImGui::Button("Delete selected line", ImVec2(-1.0f, 0.0f))) {
            view_model_.remove_line(view_model_.line_grab_idx());
        }
        ImGui::EndDisabled();

        ImGui::EndDisabled();
    }

    void render_help_section() const {
        ImGui::TextDisabled("Keybinds");
        ImGui::Separator();
        ImGui::Spacing();

        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(175, 180, 192, 255));
        ImGui::TextWrapped(
            "Simulation:\n"
            " - LPM: drag points\n\n"
            "Edition:\n"
            " - PPM: add point\n"
            " - LPM: select line or point\n"
            " - Shift + LPM on point: connect points\n"
            " - Shift + LPM on empty space: move selected point\n"
            " - Delete: remove selected point or line"
        );
        ImGui::PopStyleColor();
    }

    void render_canvas() {
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);

        if (ImGui::BeginChild("##CanvasPanel", ImVec2(0.0f, 0.0f), true,
                              ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse)) {
            const ImVec2 canvas_p0 = ImGui::GetCursorScreenPos();
            ImVec2 canvas_sz = ImGui::GetContentRegionAvail();
            canvas_sz.x = std::max(canvas_sz.x, 50.0f);
            canvas_sz.y = std::max(canvas_sz.y, 50.0f);
            const ImVec2 canvas_p1(canvas_p0.x + canvas_sz.x, canvas_p0.y + canvas_sz.y);

            ImDrawList* draw_list = ImGui::GetWindowDrawList();
            draw_list->AddRectFilled(canvas_p0, canvas_p1, IM_COL32(18, 20, 25, 255));

            ImGui::InvisibleButton(
                "##PendulumCanvas",
                canvas_sz,
                ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle
            );

            const bool is_hovered = ImGui::IsItemHovered();
            const bool is_active = ImGui::IsItemActive();
            handle_canvas_input(canvas_p0, is_hovered, is_active);

            draw_list->PushClipRect(canvas_p0, canvas_p1, true);
            draw_grid(draw_list, canvas_p0, canvas_p1);

            const int vtx_start = draw_list->VtxBuffer.Size;
            draw_pendulum(draw_list, canvas_p0);
            camera_.translate_vertices(draw_list, vtx_start, canvas_p0);

            draw_canvas_overlay(draw_list, canvas_p0);
            draw_list->PopClipRect();

        }
        ImGui::EndChild();

        ImGui::PopStyleVar(2);
    }

    void handle_canvas_input(const ImVec2 canvas_p0, const bool is_hovered, const bool is_active) {
        const ImGuiIO& io = ImGui::GetIO();

        // Moving the canvas

        // Moving
        if (is_active && ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f)) {
            camera_.move(Vec2(io.MouseDelta.x, io.MouseDelta.y));
        }

        // Scaling
        if (is_hovered && io.MouseWheel != 0.0f) {
            camera_.zoom_into(io, canvas_p0);
        }

        //

        const Vec2 mouse_world = camera_.to_world(canvas_p0, io.MousePos);

        if (is_hovered || is_active) {
            view_model_.set_mouse_pos(mouse_world);
        }

        if (view_model_.enabled()) {
            // Simulation
            if (is_hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                if (const auto hit = find_point_at(mouse_world)) {
                    view_model_.set_drag_idx(hit);
                }
            }
            if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
                view_model_.set_drag_idx(std::nullopt);
            }
            return;
        }

        // Edition
        if (is_hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            const usize prev_idx = view_model_.point_grab_idx();
            const double inv_mass = new_point_fixed_ ? 0.0 : (1.0 / std::max(new_point_mass_, 0.001));
            const usize new_idx = view_model_.add_point(mouse_world, inv_mass);

            if (auto_connect_ && prev_idx != NO_GRAB_IDX && view_model_.contains_point(prev_idx)) {
                if (!has_line_between(prev_idx, new_idx)) {
                    view_model_.add_line(prev_idx, new_idx);
                }
            }
        }

        if (is_hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            if (const auto hit_point = find_point_at(mouse_world)) {
                const usize prev_idx = view_model_.point_grab_idx();
                if (io.KeyShift && prev_idx != NO_GRAB_IDX && prev_idx != hit_point.value()) {
                    if (!has_line_between(prev_idx, hit_point.value())) {
                        view_model_.add_line(prev_idx, hit_point.value());
                    }
                }
                view_model_.set_point_grab_idx(hit_point.value());
                view_model_.set_line_grab_idx(NO_GRAB_IDX);
            } else if (io.KeyShift && view_model_.point_grab_idx() != NO_GRAB_IDX) {
                view_model_.move_point(view_model_.point_grab_idx(), mouse_world);
            } else if (const auto hit_line = find_line_at(mouse_world)) {
                view_model_.set_line_grab_idx(hit_line.value());
                view_model_.set_point_grab_idx(NO_GRAB_IDX);
            } else {
                view_model_.set_point_grab_idx(NO_GRAB_IDX);
                view_model_.set_line_grab_idx(NO_GRAB_IDX);
            }
        }

        if (ImGui::IsKeyPressed(ImGuiKey_Delete) || ImGui::IsKeyPressed(ImGuiKey_Backspace)) {
            if (view_model_.point_grab_idx() != NO_GRAB_IDX) {
                view_model_.remove_point(view_model_.point_grab_idx());
            } else if (view_model_.line_grab_idx() != NO_GRAB_IDX) {
                view_model_.remove_line(view_model_.line_grab_idx());
            }
        }
    }

    static void draw_grid(ImDrawList* draw_list, const ImVec2 p0, const ImVec2 p1) {
        constexpr float step = 40.0f;
        constexpr ImU32 grid_col = IM_COL32(255, 255, 255, 14);

        for (float x = p0.x; x < p1.x; x += step) {
            draw_list->AddLine(ImVec2(x, p0.y), ImVec2(x, p1.y), grid_col);
        }
        for (float y = p0.y; y < p1.y; y += step) {
            draw_list->AddLine(ImVec2(p0.x, y), ImVec2(p1.x, y), grid_col);
        }
    }

    void draw_pendulum(ImDrawList* draw_list, const ImVec2 canvas_p0) const {
        const auto& points = view_model_.points();
        const auto& lines = view_model_.lines();

        const float thickness = std::max(1.0f, static_cast<float>(line_width_));
        const float radius = std::max(2.0f, static_cast<float>(point_radius_));

        // 1. Lines
        for (const usize l_idx : lines | std::views::keys) {
            const Line& line = lines[l_idx];
            const ImVec2 a = camera_.to_screen(canvas_p0, points[line.p1_idx()].position());
            const ImVec2 b = camera_.to_screen(canvas_p0, points[line.p2_idx()].position());

            const bool is_selected = (l_idx == view_model_.line_grab_idx());
            const ImU32 color = is_selected
                ? IM_COL32(255, 200, 75, 255)
                : IM_COL32(180, 195, 215, 230);

            draw_list->AddLine(a, b, color, is_selected ? thickness + 1.5f : thickness);
        }

        // 2. Pull vector
        if (const auto drag = view_model_.drag_idx(); drag.has_value() && view_model_.contains_point(drag.value())) {
            const ImVec2 p = camera_.to_screen(canvas_p0, points[drag.value()].position());
            const ImVec2 m = camera_.to_screen(canvas_p0, view_model_.mouse_pos());
            draw_list->AddLine(p, m, IM_COL32(110, 210, 255, 140), 1.5f);
        }

        // 3. Points
        for (const usize p_idx : points | std::views::keys) {
            const Point& point = points[p_idx];
            const ImVec2 center = camera_.to_screen(canvas_p0, point.position());

            const bool is_fixed = (point.inverse_mass() == 0.0);
            const bool is_selected = (p_idx == view_model_.point_grab_idx());
            const bool is_dragged = (view_model_.drag_idx().has_value() && view_model_.drag_idx().value() == p_idx);

            if (is_selected || is_dragged) {
                draw_list->AddCircle(
                    center,
                    radius + 4.0f,
                    is_dragged ? IM_COL32(110, 220, 255, 220) : IM_COL32(255, 205, 80, 220),
                    0,
                    2.0f
                );
            }

            const ImU32 fill_col = is_fixed
                ? IM_COL32(235, 95, 85, 255)
                : IM_COL32(80, 175, 255, 255);
            const ImU32 border_col = IM_COL32(240, 245, 255, 220);

            draw_list->AddCircleFilled(center, radius, fill_col);
            draw_list->AddCircle(center, radius, border_col, 0, 1.5f);
        }
    }

    void draw_canvas_overlay(ImDrawList* draw_list, const ImVec2 canvas_p0) const {
        const ImVec2 text_pos(canvas_p0.x + 12.0f, canvas_p0.y + 10.0f);
        const char* badge = view_model_.enabled() ? "Simulating" : "Editing";
        const ImU32 badge_col = view_model_.enabled()
            ? IM_COL32(90, 215, 130, 200)
            : IM_COL32(240, 185, 75, 200);

        draw_list->AddText(text_pos, badge_col, badge);
    }

    GET std::optional<usize> find_point_at(const Vec2 world_pos) const {
        const double hit_radius = std::max(point_radius_ + 5.0, 10.0);
        const double hit_radius_sq = hit_radius * hit_radius;

        std::optional<usize> closest;
        double best_dist_sq = hit_radius_sq;

        const auto& points = view_model_.points();
        for (const usize p_idx : points | std::views::keys) {
            const Vec2 d = points[p_idx].position() - world_pos;
            const double dist_sq = d.dot(d);
            if (dist_sq <= best_dist_sq) {
                best_dist_sq = dist_sq;
                closest = p_idx;
            }
        }
        return closest;
    }

    GET std::optional<usize> find_line_at(const Vec2 world_pos) const {
        const double hit_dist = std::max(line_width_ * 0.5 + 5.0, 6.0);

        std::optional<usize> closest;
        double best_dist = hit_dist;

        const auto& points = view_model_.points();
        const auto& lines = view_model_.lines();
        for (const usize l_idx : lines | std::views::keys) {
            const Line& line = lines[l_idx];
            const double dist = point_to_segment_dist(
                world_pos,
                points[line.p1_idx()].position(),
                points[line.p2_idx()].position()
            );
            if (dist <= best_dist) {
                best_dist = dist;
                closest = l_idx;
            }
        }
        return closest;
    }

    bool has_line_between(const usize p1_idx, const usize p2_idx) const {
        if (p1_idx == p2_idx) {
            return true;
        }
        return std::ranges::any_of(
            view_model_.lines() | std::views::values,
            [p1_idx, p2_idx](const Line& line) {
                return line.contains(p1_idx) && line.contains(p2_idx);
            }
        );
    }

    static double point_to_segment_dist(const Vec2 p, const Vec2 a, const Vec2 b) {
        const Vec2 ab = b - a;
        const double len_sq = ab.dot(ab);
        if (len_sq <= 1e-12) {
            return (p - a).length();
        }
        const double t = std::clamp((p - a).dot(ab) / len_sq, 0.0, 1.0);
        const Vec2 proj = a + t * ab;
        return (p - proj).length();
    }
};
