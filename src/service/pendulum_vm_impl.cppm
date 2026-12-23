module;

#include <algorithm>
#include <optional>

#include "utils/macros.hpp"

export module service.pendulum_vm_impl;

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

    GET_SET_PROPERTY(Vec2, mouse_pos, override)
    GET_SET_PROPERTY(std::optional<usize>, grab_idx, override)
    PROPERTY(double, simulation_speed, override)

public:
    explicit PendulumViewModelImpl(Simulator& simulator, FrameDoubleBuffer& frame_buffer)
        : simulator_(simulator), frame_buffer_(frame_buffer) {}

    GET const VectorMap<Point>& points() const override {
        return frame_buffer_.points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame_buffer_.lines();
    }

    void set_simulation_speed(const double value) override {
        simulation_speed_ = std::max(value, 0.0);
    }

    usize add_point(const Vec2 position, const Vec2 velocity, const double inverse_mass) override {
        return frame_buffer_.add_point(position, velocity, inverse_mass);
    }
    bool remove_point(const usize p_idx) override {
        return frame_buffer_.remove_point(p_idx);
    }
    usize add_line(const usize p1_idx, const usize p2_idx, const double bounciness) override {
        return frame_buffer_.add_line(p1_idx, p2_idx, bounciness);
    }
    bool remove_line(const usize l_idx) override {
        return frame_buffer_.remove_line(l_idx);
    }

    void update(const double dt) override {
        simulator_.update(dt * simulation_speed_, frame_buffer_.frame(), frame_buffer_.last_frame(), grab_idx_, mouse_pos_);
    }
};
