module;

#include <algorithm>
#include <cmath>
#include <optional>

#include <imgui.h>

#include "utils/macros.hpp"

export module gui.scene_renderer;

import gui.imvec;
import gui.palette;
import model.camera;
import model.element;
import model.frame;
import model.line;
import model.point;
import model.structs;
import model.vec2;
import service.editor;
import service.pendulum_vm;
import utils.ints;
import utils.pin;

constexpr double GRID_STEP = 40.0;
constexpr double MIN_GRID_SPACING_PX = 16.0;
constexpr long long GRID_MAJOR_EVERY = 5;
constexpr float MIN_POINT_RADIUS_PX = 3.0f;
constexpr float MIN_LINE_THICKNESS_PX = 1.0f;
constexpr float HIGHLIGHT_RING_GAP_PX = 4.0f;

enum class Highlight {
    None,
    Hovered,
    Selected,
    Doomed,
};

export class SceneRenderer final : public PinObject {
    const PendulumViewModel& view_model_;
    const Editor& editor_;
    const Camera& camera_;

    ImDrawList* draw_list_ = nullptr;
    ImVec2 origin_{};
    ImVec2 size_{};

    std::optional<ElementRef> selection_{};
    std::optional<ElementRef> hover_{};
    std::optional<ElementRef> deletion_preview_{};

public:
    explicit SceneRenderer(const PendulumViewModel& view_model, const Editor& editor, const Camera& camera)
        : view_model_(view_model)
        , editor_(editor)
        , camera_(camera) {}

    void draw(ImDrawList* draw_list, const ImVec2 origin, const ImVec2 size) {
        draw_list_ = draw_list;
        origin_ = origin;
        size_ = size;
        selection_ = editor_.selection();
        hover_ = editor_.hover();
        deletion_preview_ = editor_.deletion_preview();

        draw_list_->AddRectFilled(origin_, imvec::add(origin_, size_), palette::CANVAS_BACKGROUND);
        draw_grid();
        draw_lines();
        draw_pending_line();
        draw_pull_vector();
        draw_points();
    }

private:
    GET const Frame& frame() const {
        return view_model_.frame();
    }

    GET ImVec2 to_screen(const Vec2 world) const {
        return imvec::add(origin_, imvec::from(camera_.to_screen(world)));
    }

    GET ImVec2 point_on_screen(const usize p_idx) const {
        return to_screen(frame().points()[p_idx].position());
    }

    // ---------- Grid ----------

    void draw_grid() const {
        const double step = grid_step();
        const Vec2 top_left = camera_.to_world(Vec2::zero());
        const Vec2 bottom_right = camera_.to_world(imvec::to_vec2(size_));

        for (double x = std::floor(top_left.x / step) * step; x <= bottom_right.x; x += step) {
            const float screen_x = to_screen(Vec2(x, 0.0)).x;
            draw_list_->AddLine(
                ImVec2(screen_x, origin_.y), ImVec2(screen_x, origin_.y + size_.y), grid_color(x, step)
            );
        }
        for (double y = std::floor(top_left.y / step) * step; y <= bottom_right.y; y += step) {
            const float screen_y = to_screen(Vec2(0.0, y)).y;
            draw_list_->AddLine(
                ImVec2(origin_.x, screen_y), ImVec2(origin_.x + size_.x, screen_y), grid_color(y, step)
            );
        }
    }

    GET double grid_step() const {
        double step = GRID_STEP;
        while (camera_.to_screen_length(step) < MIN_GRID_SPACING_PX) {
            step *= GRID_MAJOR_EVERY;
        }
        while (camera_.to_screen_length(step) > MIN_GRID_SPACING_PX * GRID_MAJOR_EVERY) {
            step /= GRID_MAJOR_EVERY;
        }
        return step;
    }

    static ImU32 grid_color(const double coordinate, const double step) {
        const long long line_number = std::llround(coordinate / step);
        return line_number % GRID_MAJOR_EVERY == 0 ? palette::GRID_MAJOR : palette::GRID_MINOR;
    }

    // ---------- Scene ----------

    void draw_lines() const {
        const auto thickness = std::max(
            MIN_LINE_THICKNESS_PX, static_cast<float>(camera_.to_screen_length(view_model_.params().line_width))
        );

        for (const auto& [idx, line] : frame().lines()) {
            const ImVec2 a = point_on_screen(line.p1_idx());
            const ImVec2 b = point_on_screen(line.p2_idx());

            switch (highlight(ElementRef::line(idx))) {
                case Highlight::Doomed:
                    draw_list_->AddLine(a, b, palette::DOOMED, thickness + 2.0f);
                    break;
                case Highlight::Selected:
                    draw_list_->AddLine(a, b, palette::SELECTED, thickness + 2.0f);
                    break;
                case Highlight::Hovered:
                    draw_list_->AddLine(a, b, palette::HOVERED, thickness + 4.0f);
                    draw_list_->AddLine(a, b, palette::LINE, thickness);
                    break;
                case Highlight::None:
                    draw_list_->AddLine(a, b, palette::LINE, thickness);
                    break;
            }
        }
    }

    void draw_pending_line() const {
        if (const auto start = editor_.line_start()) {
            draw_list_->AddLine(point_on_screen(start.value()), to_screen(editor_.cursor()), palette::PENDING_LINE, 2.0f);
        }
    }

    void draw_pull_vector() const {
        if (const auto dragged = view_model_.physical_drag_idx(); dragged.has_value() && frame().contains_point(dragged.value())) {
            draw_list_->AddLine(point_on_screen(dragged.value()), to_screen(view_model_.mouse_pos()), palette::DRAGGED, 1.5f);
        }
    }

    void draw_points() const {
        const auto radius = std::max(
            MIN_POINT_RADIUS_PX, static_cast<float>(camera_.to_screen_length(view_model_.params().point_radius))
        );
        const auto dragged = view_model_.physical_drag_idx();

        for (const auto& [idx, point] : frame().points()) {
            const ImVec2 center = to_screen(point.position());

            draw_list_->AddCircleFilled(center, radius, point.fixed() ? palette::POINT_FIXED : palette::POINT_DYNAMIC);
            draw_list_->AddCircle(center, radius, palette::POINT_BORDER, 0, 1.5f);

            if (const auto ring = ring_color(highlight(ElementRef::point(idx)), dragged == idx)) {
                draw_list_->AddCircle(center, radius + HIGHLIGHT_RING_GAP_PX, ring.value(), 0, 2.0f);
            }
        }
    }

    static std::optional<ImU32> ring_color(const Highlight highlight, const bool is_dragged) {
        switch (highlight) {
            case Highlight::Doomed: return palette::DOOMED;
            case Highlight::Selected: return palette::SELECTED;
            case Highlight::Hovered: return palette::HOVERED;
            case Highlight::None: break;
        }
        return is_dragged ? std::optional(palette::DRAGGED) : std::nullopt;
    }

    // ---------- Highlights ----------

    GET Highlight highlight(const ElementRef element) const {
        if (is_doomed(element)) return Highlight::Doomed;
        if (selection_ == element) return Highlight::Selected;
        if (hover_ == element) return Highlight::Hovered;
        return Highlight::None;
    }

    GET bool is_doomed(const ElementRef element) const {
        if (!deletion_preview_.has_value()) return false;
        if (deletion_preview_ == element) return true;

        const bool removed_with_point = element.is_line() && deletion_preview_->is_point();
        return removed_with_point && frame().lines()[element.idx].contains(deletion_preview_->idx);
    }
};
