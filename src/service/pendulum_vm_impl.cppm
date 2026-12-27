module;

#include <optional>

#include "model/simulation_params.hpp"
#include "utils/macros.hpp"

export module service.pendulum_vm_impl;

import model.frame;
import model.line;
import model.point;
import model.vec2;
import service.frame_buffer;
import service.pendulum_vm;
import service.simulator;
import utils.ints;
import utils.vector_map;

export class PendulumViewModelImpl final : public PendulumViewModel {
    Simulator& simulator_;
    FrameBuffer& frame_buffer_;

    PROPERTY(bool, enabled, override)
    PROPERTY(usize, point_grab_idx, override)
    PROPERTY(usize, line_grab_idx, override)
    GET_SET_PROPERTY(Vec2, mouse_pos, override)
    PROPERTY(std::optional<usize>, drag_idx, override)

public:
    explicit PendulumViewModelImpl(Simulator& simulator, FrameBuffer& frame_buffer)
        : simulator_(simulator)
        , frame_buffer_(frame_buffer)
        , point_grab_idx_(NO_GRAB_IDX)
        , line_grab_idx_(NO_GRAB_IDX) {}

    GET const VectorMap<Point>& points() const override {
        return frame_buffer_.points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame_buffer_.lines();
    }

    GET bool contains_point(const usize idx) const override {
        return frame_buffer_.contains_point(idx);
    }
    GET bool contains_line(const usize idx) const override {
        return frame_buffer_.contains_line(idx);
    }

    usize add_point(const Vec2 position, const double inverse_mass) override {
        const usize idx = frame_buffer_.add_point(position, inverse_mass);
        set_point_grab_idx(idx);
        return idx;
    }
    usize add_line(const usize p1_idx, const usize p2_idx) override {
        const usize idx = frame_buffer_.add_line(p1_idx, p2_idx);
        set_line_grab_idx(idx);
        return idx;
    }

    bool move_point(usize idx, Vec2 position) override {
        return frame_buffer_.move_point(idx, position);
    }

    bool remove_point(const usize idx) override {
        const bool result = frame_buffer_.remove_point(idx);
        grab_normalize();
        return result;
    }
    bool remove_line(const usize idx) override {
        const bool result = frame_buffer_.remove_line(idx);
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

    void set_params(const SimulatorParams params) override {
        simulator_.set_params(params);
    }

    void set_frame(Frame frame) override {
        grab_normalize();
        frame_buffer_.set_new_frame(frame);
    }

    void update(const double dt) override {
        if (enabled_) {
            simulator_.update(dt, frame_buffer_.frame(), frame_buffer_.last_frame(), drag_idx_, mouse_pos_);
        }
    }

private:
    void grab_normalize() {
        if (enabled_ || !frame_buffer_.contains_point(point_grab_idx_)) {
            point_grab_idx_ = NO_GRAB_IDX;
        }
        if (enabled_ || !frame_buffer_.contains_line(line_grab_idx_)) {
            line_grab_idx_ = NO_GRAB_IDX;
        }
        if (drag_idx_.has_value() && !frame_buffer_.contains_point(drag_idx_.value())) {
            drag_idx_.reset();
        }
    }
};
