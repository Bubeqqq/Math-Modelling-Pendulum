module;

#include <algorithm>
#include <string>

#include <imgui.h>

#include "utils/macros.hpp"

export module gui.canvas.grid_renderer;

import gui.common.palette;
import lib.imvec;
import utils.pin;
import viewmodel.canvas.grid;

constexpr double MIN_GRID_SPACING_PX = 20.0;
constexpr float AXIS_THICKNESS = 1.5f;
constexpr float AXIS_TICK_PX = 4.0f;
constexpr float AXIS_LABEL_PADDING_PX = 4.0f;
constexpr float AXIS_LABEL_MARGIN_PX = 6.0f;

export struct ScreenSpan final {
    float top;
    float bottom;

    GET bool overlaps(const float other_top, const float other_bottom) const {
        return top < other_bottom && bottom > other_top;
    }
};

export class GridRenderer final : public PinObject {
    const GridViewModel& grid_;

    ImDrawList* draw_list_ = nullptr;
    ImVec2 origin_{};
    ImVec2 size_{};

    ScreenSpan x_axis_labels_{};

public:
    explicit GridRenderer(const GridViewModel& grid)
        : grid_(grid) {}

    GET ScreenSpan x_axis_labels() const noexcept {
        return x_axis_labels_;
    }

    void draw(ImDrawList* draw_list, const ImVec2 origin, const ImVec2 size) {
        draw_list_ = draw_list;
        origin_ = origin;
        size_ = size;

        const GridLayout layout = grid_.layout(MIN_GRID_SPACING_PX);
        draw_list_->AddRectFilled(origin_, imvec::add(origin_, size_), palette::CANVAS_BACKGROUND);
        draw_lines(layout);
        draw_axes(layout);
    }

private:
    void draw_lines(const GridLayout& layout) const {
        for (const GridLine& line : layout.vertical) {
            const float x = origin_.x + static_cast<float>(line.screen);
            draw_list_->AddLine(ImVec2(x, origin_.y), ImVec2(x, origin_.y + size_.y), line_color(line));
        }
        for (const GridLine& line : layout.horizontal) {
            const float y = origin_.y + static_cast<float>(line.screen);
            draw_list_->AddLine(ImVec2(origin_.x, y), ImVec2(origin_.x + size_.x, y), line_color(line));
        }
    }

    // Axis labels stick to the canvas edge when the axis itself is out of view.
    void draw_axes(const GridLayout& layout) {
        const float line_height = ImGui::GetTextLineHeight();
        const ImVec2 world_origin = imvec::add(origin_, imvec::from(layout.origin));
        const float axis_x_y = std::clamp(
            world_origin.y, origin_.y + AXIS_LABEL_MARGIN_PX, origin_.y + size_.y - line_height - AXIS_LABEL_MARGIN_PX
        );
        const float axis_y_x = std::clamp(
            world_origin.x, origin_.x + AXIS_LABEL_MARGIN_PX, origin_.x + size_.x - AXIS_LABEL_MARGIN_PX
        );

        x_axis_labels_ = {
            axis_x_y - line_height - AXIS_LABEL_PADDING_PX,
            axis_x_y + line_height + AXIS_LABEL_PADDING_PX,
        };

        draw_list_->AddLine(ImVec2(origin_.x, world_origin.y), ImVec2(origin_.x + size_.x, world_origin.y), palette::AXIS, AXIS_THICKNESS);
        draw_list_->AddLine(ImVec2(world_origin.x, origin_.y), ImVec2(world_origin.x, origin_.y + size_.y), palette::AXIS, AXIS_THICKNESS);

        for (const AxisTick& tick : layout.x_ticks) {
            const float x = origin_.x + static_cast<float>(tick.screen);
            draw_list_->AddLine(
                ImVec2(x, world_origin.y - AXIS_TICK_PX), ImVec2(x, world_origin.y + AXIS_TICK_PX), palette::AXIS, AXIS_THICKNESS
            );
            draw_list_->AddText(ImVec2(x + AXIS_LABEL_PADDING_PX, axis_x_y + AXIS_LABEL_PADDING_PX), palette::AXIS_LABEL, tick.label.c_str());
        }

        for (const AxisTick& tick : layout.y_ticks) {
            const float y = origin_.y + static_cast<float>(tick.screen);
            draw_list_->AddLine(
                ImVec2(world_origin.x - AXIS_TICK_PX, y), ImVec2(world_origin.x + AXIS_TICK_PX, y), palette::AXIS, AXIS_THICKNESS
            );
            draw_list_->AddText(
                ImVec2(label_x_beside(axis_y_x, tick.label), y - line_height - AXIS_LABEL_PADDING_PX), palette::AXIS_LABEL, tick.label.c_str()
            );
        }

        draw_list_->AddText(
            ImVec2(label_x_beside(axis_y_x, "0"), axis_x_y + AXIS_LABEL_PADDING_PX), palette::AXIS_LABEL, "0"
        );
        draw_list_->AddText(
            ImVec2(origin_.x + size_.x - 3.0f * line_height, axis_x_y - line_height - AXIS_LABEL_PADDING_PX), palette::AXIS_LABEL, "x [m]"
        );
        draw_list_->AddText(
            ImVec2(label_x_beside(axis_y_x, "y [m]"), origin_.y + 2.0f * line_height), palette::AXIS_LABEL, "y [m]"
        );
    }

    static ImU32 line_color(const GridLine& line) {
        return line.major ? palette::GRID_MAJOR : palette::GRID_MINOR;
    }

    GET float label_x_beside(const float axis_x, const std::string& label) const {
        const float width = ImGui::CalcTextSize(label.c_str()).x;
        const bool fits_on_right = axis_x + AXIS_LABEL_PADDING_PX + width <= origin_.x + size_.x - AXIS_LABEL_MARGIN_PX;
        return fits_on_right ? axis_x + AXIS_LABEL_PADDING_PX : axis_x - AXIS_LABEL_PADDING_PX - width;
    }
};
