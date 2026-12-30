module;

#include <optional>

#include "utils/macros.hpp"

export module service.editor;

import model.element;
import model.frame;
import model.picking;
import model.structs;
import model.vec2;
import service.pendulum_vm;
import utils.ints;
import utils.pin;

export enum class Tool {
    Select,
    AddPoint,
    AddLine,
    Delete,
};

export class Editor final : public PinObject {
    PendulumViewModel& view_model_;

    std::optional<ElementRef> selection_{};
    std::optional<ElementRef> hover_{};
    std::optional<usize> line_start_{};
    bool dragging_ = false;

    PROPERTY(Tool, tool)
    GET_SET_PROPERTY(EditorParams, params)
    PROPERTY(Vec2, cursor)

public:
    explicit Editor(PendulumViewModel& view_model, const EditorParams& params)
        : view_model_(view_model)
        , params_(params) {}

    void set_tool(const Tool tool) {
        tool_ = tool;
        line_start_.reset();
    }

    GET std::optional<ElementRef> selection() const {
        return existing(selection_);
    }

    GET std::optional<usize> selected_point() const {
        const auto selected = selection();
        return selected.has_value() && selected->is_point() ? std::optional(selected->idx) : std::nullopt;
    }

    GET std::optional<ElementRef> hover() const {
        return existing(hover_);
    }

    GET std::optional<ElementRef> deletion_preview() const {
        return tool_ == Tool::Delete ? hover() : std::nullopt;
    }

    GET std::optional<usize> line_start() const {
        return line_start_.has_value() && frame().contains_point(line_start_.value()) ? line_start_ : std::nullopt;
    }

    void select(const std::optional<ElementRef> element) {
        selection_ = element;
    }

    void move_cursor(const Vec2 world_pos, const double search_radius) {
        cursor_ = world_pos;
        hover_ = picking::nearest(frame(), world_pos, tolerance(search_radius), pick_filter());

        if (dragging_) {
            view_model_.drag_to(world_pos);
        }
    }

    void clear_hover() {
        hover_.reset();
    }

    void press() {
        switch (tool_) {
            case Tool::Select: press_select(); break;
            case Tool::AddPoint: press_add_point(); break;
            case Tool::AddLine: press_add_line(); break;
            case Tool::Delete: press_delete(); break;
        }
    }

    void release() {
        if (dragging_) {
            view_model_.end_drag();
            dragging_ = false;
        }
    }

    void cancel() {
        if (line_start_.has_value()) {
            line_start_.reset();
        } else {
            selection_.reset();
        }
    }

    void delete_selection() {
        if (const auto selected = selection()) {
            view_model_.remove(selected.value());
            selection_.reset();
        }
    }

private:
    GET const Frame& frame() const {
        return view_model_.frame();
    }

    GET std::optional<ElementRef> existing(const std::optional<ElementRef> element) const {
        return element.has_value() && frame().contains(element.value()) ? element : std::nullopt;
    }

    GET picking::Tolerance tolerance(const double search_radius) const {
        const SimulationParams& params = view_model_.params();
        return {
            .search_radius = search_radius,
            .point_radius = params.point_radius,
            .line_half_width = 0.5 * params.line_width,
        };
    }

    GET picking::Filter pick_filter() const {
        const bool points_only = tool_ == Tool::AddPoint || tool_ == Tool::AddLine;
        return points_only ? picking::Filter::PointsOnly : picking::Filter::Any;
    }

    void press_select() {
        selection_ = hover();

        if (const auto point_idx = selected_point()) {
            view_model_.begin_drag(point_idx.value(), cursor_);
            dragging_ = true;
        }
    }

    void press_add_point() {
        if (const auto hit = hover()) {
            selection_ = hit;
            return;
        }

        const auto connect_to = params_.auto_connect ? selected_point() : std::nullopt;
        const usize idx = view_model_.add_point(cursor_, params_.new_point_mass, params_.new_point_fixed, connect_to);
        selection_ = ElementRef::point(idx);
    }

    void press_add_line() {
        const auto hit = hover();
        if (!hit.has_value()) {
            line_start_.reset();
            return;
        }

        const usize point_idx = hit->idx;
        const auto start = line_start();

        if (start == point_idx) {
            line_start_.reset();
            return;
        }

        if (start.has_value()) {
            view_model_.add_line(start.value(), point_idx);
        }
        line_start_ = point_idx;
        selection_ = hit;
    }

    void press_delete() {
        if (const auto hit = hover()) {
            view_model_.remove(hit.value());
            hover_.reset();
        }
    }
};
