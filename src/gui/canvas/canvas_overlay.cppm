module;

#include <format>
#include <string>

#include <imgui.h>

export module gui.canvas.canvas_overlay;

import gui.canvas.grid_renderer;
import gui.common.palette;
import model.math.vec2;
import model.simulation_state;
import utils.pin;
import viewmodel.canvas.overlay;

constexpr float OVERLAY_MARGIN = 10.0f;
constexpr float OVERLAY_LINE_GAP = 2.0f;
constexpr double SLOW_SPEED_RATIO = 0.95;

// Texts on the canvas corners. They move away from the x axis labels when those run along the top or bottom edge.
export class CanvasOverlay final : public PinObject {
    const OverlayViewModel& overlay_;

public:
    explicit CanvasOverlay(const OverlayViewModel& overlay)
        : overlay_(overlay) {}

    void draw(ImDrawList* draw_list, const ImVec2 origin, const ImVec2 size, const bool hovered, const ScreenSpan axis_labels) const {
        const float line_height = ImGui::GetTextLineHeight();
        const float left = origin.x + OVERLAY_MARGIN;
        const float right = origin.x + size.x - OVERLAY_MARGIN;

        float top = origin.y + OVERLAY_MARGIN;
        if (axis_labels.overlaps(top, top + 2.0f * line_height + OVERLAY_LINE_GAP)) {
            top = axis_labels.bottom + OVERLAY_LINE_GAP;
        }

        float bottom = origin.y + size.y - line_height - OVERLAY_MARGIN;
        if (axis_labels.overlaps(bottom, bottom + line_height)) {
            bottom = axis_labels.top - line_height - OVERLAY_LINE_GAP;
        }

        const SimulationState state = overlay_.state();
        draw_list->AddText(ImVec2(left, top), palette::state_color(state), palette::state_label(state));

        const ImGuiIO& io = ImGui::GetIO();
        const std::string fps = std::format("{:.0f} FPS ({:.1f} ms)", io.Framerate, 1000.0f / io.Framerate);
        draw_right_aligned(draw_list, right, top, palette::MUTED_TEXT, fps);

        const double target_speed = overlay_.target_speed();
        const double real_speed = overlay_.real_speed();
        const bool falling_behind = state == SimulationState::Running && real_speed < target_speed * SLOW_SPEED_RATIO;
        const std::string speed = std::format("Speed: {:.2f}x / {:.2f}x", real_speed, target_speed);
        draw_right_aligned(
            draw_list, right, top + line_height + OVERLAY_LINE_GAP, falling_behind ? palette::WARNING_TEXT : palette::MUTED_TEXT, speed
        );

        const std::string hint = overlay_.tool_hint();
        draw_list->AddText(ImVec2(left, bottom), palette::MUTED_TEXT, hint.c_str());

        if (hovered) {
            const Vec2 cursor = overlay_.cursor();
            draw_right_aligned(draw_list, right, bottom, palette::MUTED_TEXT, std::format("x {:.3f} m   y {:.3f} m", cursor.x, cursor.y));
        }
    }

private:
    static void draw_right_aligned(ImDrawList* draw_list, const float right, const float y, const ImU32 color, const std::string& text) {
        draw_list->AddText(ImVec2(right - ImGui::CalcTextSize(text.c_str()).x, y), color, text.c_str());
    }
};
