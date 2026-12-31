module;

#include <algorithm>
#include <optional>

#include <imgui.h>

#include "utils/macros.hpp"

export module gui.canvas.shape_renderer;

import gui.common.palette;
import lib.imvec;
import model.math.vec2;
import utils.pin;
import viewmodel.canvas.scene_drawing;
import viewmodel.canvas.viewport;

constexpr float MIN_POINT_RADIUS_PX = 3.0f;
constexpr float MIN_LINE_THICKNESS_PX = 1.0f;
constexpr float HIGHLIGHT_RING_GAP_PX = 4.0f;

export class ShapeRenderer final : public PinObject {
    const SceneDrawingViewModel& drawing_;
    const ViewportViewModel& viewport_;

    ImDrawList* draw_list_ = nullptr;
    ImVec2 origin_{};

public:
    explicit ShapeRenderer(const SceneDrawingViewModel& drawing, const ViewportViewModel& viewport)
        : drawing_(drawing)
        , viewport_(viewport) {}

    void draw(ImDrawList* draw_list, const ImVec2 origin) {
        draw_list_ = draw_list;
        origin_ = origin;

        draw_rods();
        draw_pending_rod();
        draw_pull_vector();
        draw_points();
    }

private:
    GET ImVec2 to_screen(const Vec2 world) const {
        return imvec::add(origin_, imvec::from(viewport_.to_screen(world)));
    }

    void draw_rods() const {
        const auto thickness = std::max(MIN_LINE_THICKNESS_PX, static_cast<float>(viewport_.to_screen_length(drawing_.rod_width())));

        for (const RodShape& rod : drawing_.rod_shapes()) {
            const ImVec2 a = to_screen(rod.start);
            const ImVec2 b = to_screen(rod.end);

            switch (rod.highlight) {
                case Highlight::Doomed:
                    draw_list_->AddLine(a, b, palette::DOOMED, thickness + 2.0f);
                    break;
                case Highlight::Selected:
                    draw_list_->AddLine(a, b, palette::SELECTED, thickness + 2.0f);
                    break;
                case Highlight::Hovered:
                    draw_list_->AddLine(a, b, palette::HOVERED, thickness + 4.0f);
                    draw_list_->AddLine(a, b, palette::ROD, thickness);
                    break;
                case Highlight::None:
                    draw_list_->AddLine(a, b, palette::ROD, thickness);
                    break;
            }
        }
    }

    void draw_pending_rod() const {
        if (const auto rod = drawing_.pending_rod()) {
            draw_list_->AddLine(to_screen(rod->start), to_screen(rod->end), palette::PENDING_ROD, 2.0f);
        }
    }

    void draw_pull_vector() const {
        if (const auto pull = drawing_.pull_line()) {
            draw_list_->AddLine(to_screen(pull->start), to_screen(pull->end), palette::DRAGGED, 1.5f);
        }
    }

    void draw_points() const {
        const auto radius = std::max(MIN_POINT_RADIUS_PX, static_cast<float>(viewport_.to_screen_length(drawing_.point_radius())));

        for (const PointShape& point : drawing_.point_shapes()) {
            const ImVec2 center = to_screen(point.position);

            draw_list_->AddCircleFilled(center, radius, point.fixed ? palette::POINT_FIXED : palette::POINT_DYNAMIC);
            draw_list_->AddCircle(center, radius, palette::POINT_BORDER, 0, 1.5f);

            if (const auto ring = ring_color(point.highlight, point.pulled)) {
                draw_list_->AddCircle(center, radius + HIGHLIGHT_RING_GAP_PX, ring.value(), 0, 2.0f);
            }
        }
    }

    static std::optional<ImU32> ring_color(const Highlight highlight, const bool pulled) {
        switch (highlight) {
            case Highlight::Doomed: return palette::DOOMED;
            case Highlight::Selected: return palette::SELECTED;
            case Highlight::Hovered: return palette::HOVERED;
            case Highlight::None: break;
        }
        return pulled ? std::optional(palette::DRAGGED) : std::nullopt;
    }
};
