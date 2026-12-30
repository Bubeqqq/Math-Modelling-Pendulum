module;

#include <algorithm>
#include <format>
#include <string>

#include <imgui.h>

#include "utils/macros.hpp"

export module gui.canvas;

import gui.imvec;
import gui.palette;
import gui.scene_renderer;
import gui.toolbar;
import model.camera;
import model.vec2;
import service.editor;
import service.pendulum_vm;
import utils.pin;

constexpr float MIN_CANVAS_SIZE = 50.0f;
constexpr double PICK_RADIUS_PX = 14.0;
constexpr double KEYBOARD_PAN_SPEED = 700.0;
constexpr float OVERLAY_MARGIN = 10.0f;

export class Canvas final : public PinObject {
    PendulumViewModel& view_model_;
    Editor& editor_;
    Camera& camera_;

    Toolbar toolbar_;
    SceneRenderer renderer_;
    bool fit_requested_ = false;

public:
    explicit Canvas(PendulumViewModel& view_model, Editor& editor, Camera& camera)
        : view_model_(view_model)
        , editor_(editor)
        , camera_(camera)
        , toolbar_(view_model, editor)
        , renderer_(view_model, editor, camera) {}

    void render(const double dt) {
        const ToolbarActions actions = toolbar_.render();
        fit_requested_ |= actions.fit_view;
        if (actions.reset_view) {
            camera_.reset();
        }

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);

        constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
        if (ImGui::BeginChild("##CanvasPanel", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Borders, flags)) {
            render_scene(dt);
        }
        ImGui::EndChild();

        ImGui::PopStyleVar(2);
    }

private:
    void render_scene(const double dt) {
        const ImVec2 origin = ImGui::GetCursorScreenPos();
        const ImVec2 available = ImGui::GetContentRegionAvail();
        const ImVec2 size(std::max(available.x, MIN_CANVAS_SIZE), std::max(available.y, MIN_CANVAS_SIZE));

        ImGui::InvisibleButton(
            "##Scene",
            size,
            ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight | ImGuiButtonFlags_MouseButtonMiddle
        );
        const bool hovered = ImGui::IsItemHovered();
        const bool active = ImGui::IsItemActive();

        handle_camera_input(origin, hovered, active, dt);
        if (fit_requested_) {
            fit_view(size);
        }
        handle_editor_input(origin, hovered, active);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        draw_list->PushClipRect(origin, imvec::add(origin, size), true);
        renderer_.draw(draw_list, origin, size);
        draw_overlay(draw_list, origin, size);
        draw_list->PopClipRect();
    }

    // ---------- Input ----------

    void handle_camera_input(const ImVec2 origin, const bool hovered, const bool active, const double dt) {
        const ImGuiIO& io = ImGui::GetIO();

        if (active && ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f)) {
            camera_.pan(imvec::to_vec2(io.MouseDelta));
        }
        if (hovered && io.MouseWheel != 0.0f) {
            camera_.zoom_at(local_mouse_pos(origin), io.MouseWheel);
        }

        if (io.WantTextInput || io.KeyCtrl) return;

        camera_.pan(keyboard_pan_direction() * (-KEYBOARD_PAN_SPEED * dt));
        if (ImGui::IsKeyPressed(ImGuiKey_F, false)) {
            fit_requested_ = true;
        }
        if (ImGui::IsKeyPressed(ImGuiKey_R, false)) {
            camera_.reset();
        }
    }

    void handle_editor_input(const ImVec2 origin, const bool hovered, const bool active) {
        if (hovered || active) {
            editor_.move_cursor(camera_.to_world(local_mouse_pos(origin)), camera_.to_world_length(PICK_RADIUS_PX));
        } else {
            editor_.clear_hover();
        }

        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            editor_.press();
        }
        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            editor_.cancel();
        }
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            editor_.release();
        }
    }

    static Vec2 local_mouse_pos(const ImVec2 origin) {
        return imvec::to_vec2(imvec::subtract(ImGui::GetIO().MousePos, origin));
    }

    static Vec2 keyboard_pan_direction() {
        Vec2 direction = Vec2::zero();
        if (ImGui::IsKeyDown(ImGuiKey_W) || ImGui::IsKeyDown(ImGuiKey_UpArrow)) direction += Vec2::up();
        if (ImGui::IsKeyDown(ImGuiKey_S) || ImGui::IsKeyDown(ImGuiKey_DownArrow)) direction += Vec2::down();
        if (ImGui::IsKeyDown(ImGuiKey_A) || ImGui::IsKeyDown(ImGuiKey_LeftArrow)) direction += Vec2::left();
        if (ImGui::IsKeyDown(ImGuiKey_D) || ImGui::IsKeyDown(ImGuiKey_RightArrow)) direction += Vec2::right();
        return direction;
    }

    void fit_view(const ImVec2 size) {
        fit_requested_ = false;
        if (const auto bounds = view_model_.frame().bounds()) {
            camera_.fit(bounds.value(), imvec::to_vec2(size));
        } else {
            camera_.reset();
        }
    }

    // ---------- Overlay ----------

    void draw_overlay(ImDrawList* draw_list, const ImVec2 origin, const ImVec2 size) const {
        const SimulationState state = view_model_.state();
        draw_list->AddText(
            ImVec2(origin.x + OVERLAY_MARGIN, origin.y + OVERLAY_MARGIN),
            palette::state_color(state),
            palette::state_label(state)
        );

        const ImGuiIO& io = ImGui::GetIO();
        const std::string fps = std::format("{:.0f} FPS ({:.1f} ms)", io.Framerate, 1000.0f / io.Framerate);
        const float fps_width = ImGui::CalcTextSize(fps.c_str()).x;
        draw_list->AddText(
            ImVec2(origin.x + size.x - fps_width - OVERLAY_MARGIN, origin.y + OVERLAY_MARGIN),
            palette::MUTED_TEXT,
            fps.c_str()
        );

        const std::string hint = tool_hint();
        draw_list->AddText(
            ImVec2(origin.x + OVERLAY_MARGIN, origin.y + size.y - ImGui::GetTextLineHeight() - OVERLAY_MARGIN),
            palette::MUTED_TEXT,
            hint.c_str()
        );
    }

    GET std::string tool_hint() const {
        switch (editor_.tool()) {
            case Tool::Select:
                return "Select: click to select, drag a point to move it";
            case Tool::AddPoint:
                return "Point: click empty space to add a point, click a point to continue from it";
            case Tool::AddLine:
                if (const auto start = editor_.line_start()) {
                    return std::format("Rod: click a point to connect it with #{}   (RMB / Esc: cancel)", start.value());
                }
                return "Rod: click the first point";
            case Tool::Delete:
                return "Delete: click the highlighted element to remove it";
        }
        return {};
    }
};
