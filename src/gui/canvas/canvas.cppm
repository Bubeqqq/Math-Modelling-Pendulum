module;

#include <algorithm>

#include <imgui.h>

export module gui.canvas.canvas;

import gui.canvas.canvas_overlay;
import gui.canvas.grid_renderer;
import gui.canvas.shape_renderer;
import gui.canvas.toolbar;
import lib.imvec;
import model.math.vec2;
import utils.pin;
import viewmodel.canvas.grid;
import viewmodel.canvas.overlay;
import viewmodel.canvas.pointer;
import viewmodel.canvas.scene_drawing;
import viewmodel.canvas.viewport;
import viewmodel.state.tools;

constexpr float MIN_CANVAS_SIZE = 50.0f;
constexpr double PICK_RADIUS_PX = 14.0;

export class Canvas final : public PinObject {
    ViewportViewModel& viewport_;
    PointerViewModel& pointer_;

    Toolbar toolbar_;
    GridRenderer grid_;
    ShapeRenderer shapes_;
    CanvasOverlay overlay_;

public:
    explicit Canvas(
        ViewportViewModel& viewport,
        PointerViewModel& pointer,
        const OverlayViewModel& overlay,
        const GridViewModel& grid,
        const SceneDrawingViewModel& drawing,
        ToolsViewModel& tools
    )
        : viewport_(viewport)
        , pointer_(pointer)
        , toolbar_(tools, viewport)
        , grid_(grid)
        , shapes_(drawing, viewport)
        , overlay_(overlay) {}

    void render(const float width) {
        toolbar_.render(width);

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);

        constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
        if (ImGui::BeginChild("##CanvasPanel", ImVec2(width, 0.0f), ImGuiChildFlags_Borders, flags)) {
            render_scene();
        }
        ImGui::EndChild();

        ImGui::PopStyleVar(2);
    }

private:
    void render_scene() {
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

        viewport_.set_size(imvec::to_vec2(size));
        handle_view_input(origin, hovered, active);
        handle_pointer_input(origin, hovered, active);

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        draw_list->PushClipRect(origin, imvec::add(origin, size), true);
        grid_.draw(draw_list, origin, size);
        shapes_.draw(draw_list, origin);
        overlay_.draw(draw_list, origin, size, hovered, grid_.x_axis_labels());
        draw_list->PopClipRect();
    }

    void handle_view_input(const ImVec2 origin, const bool hovered, const bool active) {
        const ImGuiIO& io = ImGui::GetIO();

        if (active && ImGui::IsMouseDragging(ImGuiMouseButton_Middle, 0.0f)) {
            viewport_.pan(imvec::to_vec2(io.MouseDelta));
        }
        if (hovered && io.MouseWheel != 0.0f) {
            viewport_.zoom_at(local_mouse_pos(origin), io.MouseWheel);
        }
    }

    void handle_pointer_input(const ImVec2 origin, const bool hovered, const bool active) {
        if (hovered || active) {
            pointer_.moved(local_mouse_pos(origin), PICK_RADIUS_PX);
        } else {
            pointer_.left();
        }

        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            pointer_.pressed();
        }
        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
            pointer_.cancel();
        }
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            pointer_.released();
        }
    }

    static Vec2 local_mouse_pos(const ImVec2 origin) {
        return imvec::to_vec2(imvec::subtract(ImGui::GetIO().MousePos, origin));
    }
};
