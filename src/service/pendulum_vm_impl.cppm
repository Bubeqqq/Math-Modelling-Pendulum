module;

#include <optional>

#include "utils/macros.hpp"

export module service.pendulum_vm_impl;

import model.frame;
import model.line;
import model.point;
import model.vec2;
import service.frame_double_buffer;
import service.pendulum_vm;
import service.simulator;
import utils.ints;
import utils.vector_map;

export class PendulumViewModelImpl final : public PendulumViewModel {
    Simulator& simulator_;
    FrameDoubleBuffer& frame_buffer_;

    PROPERTY(bool, enabled, override)
    PROPERTY(usize, point_grab_idx, override)
    PROPERTY(usize, line_grab_idx, override)
    GET_SET_PROPERTY(Vec2, mouse_pos, override)
    PROPERTY(std::optional<usize>, drag_idx, override)

public:
    explicit PendulumViewModelImpl(Simulator& simulator, FrameDoubleBuffer& frame_buffer)
        : simulator_(simulator)
        , frame_buffer_(frame_buffer)
        , point_grab_idx_(NO_GRAB_IDX)
        , line_grab_idx_(NO_GRAB_IDX) {}

    GET const VectorMap<Point>& points() const override {
        return frame().points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame().lines();
    }

    GET bool contains_point(const usize p_idx) const override {
        return frame().contains_point(p_idx);
    }
    GET bool contains_line(const usize l_idx) const override {
        return frame().contains_line(l_idx);
    }

    usize add_point(const Vec2 position, const double inverse_mass) override {
        const usize idx = frame().add_point(position, inverse_mass);
        set_point_grab_idx(idx);
        return idx;
    }
    usize add_line(const usize p1_idx, const usize p2_idx) override {
        const usize idx = frame().add_line(p1_idx, p2_idx);
        set_line_grab_idx(idx);
        return idx;
    }

    bool remove_point(const usize p_idx) override {
        const bool result = frame().remove_point(p_idx);
        grab_normalize();
        return result;
    }
    bool remove_line(const usize l_idx) override {
        const bool result = frame().remove_line(l_idx);
        grab_normalize();
        return result;
    }

    void set_point_grab_idx(const usize value) override {
        point_grab_idx_ = value;
        grab_normalize();
    }
    void set_line_grab_idx(const usize value) override {
        line_grab_idx_ = value;
        grab_normalize();
    }
    void set_drag_idx(const std::optional<usize> value) override {
        drag_idx_ = value;
        grab_normalize();
    }
    void set_enabled(const bool value) override {
        enabled_ = value;
        grab_normalize();
    }

    void update(const double dt) override {
        if (enabled_) {
            simulator_.update(dt, frame_buffer_.frame(), frame_buffer_.last_frame(), drag_idx_, mouse_pos_);
        }
    }

private:
    TEMPLATE_GET_TWICE((Frame& frame()), ({ return frame_buffer_.frame(); }))

    void grab_normalize() {
        if (enabled_ || !frame().contains_point(point_grab_idx_)) {
            point_grab_idx_ = NO_GRAB_IDX;
        }
        if (enabled_ || !frame().contains_line(line_grab_idx_)) {
            line_grab_idx_ = NO_GRAB_IDX;
        }
        if (drag_idx_.has_value() && !frame().contains_point(drag_idx_.value())) {
            drag_idx_.reset();
        }
    }
};
