module;

#include <optional>

#include "utils/macros.hpp"

export module service.pendulum_vm_impl;

import model.frame;
import model.line;
import model.structs;
import model.point;
import model.vec2;
import service.pendulum_vm;
import service.simulator;
import utils.ints;
import utils.vector_map;

#define $_GRAB_NORM_SET_IMPL(type, name) \
    void set_##name(const type value) override { \
        name##_ = value; \
        grab_normalize(); \
    }

#define $_COLLECTION_PARTIAL_IMPL(type, name) \
    GET const VectorMap<type>& name##s() const override { \
        return frame_.name##s(); \
    } \
    GET bool contains_##name(const usize idx) const override { \
        return frame_.contains_##name(idx); \
    } \
    bool remove_##name(const usize idx) override { \
        const bool result = frame_.remove_##name(idx); \
        grab_normalize(); \
        return result; \
    }

export class PendulumViewModelImpl final : public PendulumViewModel {
    Simulator& simulator_;

    Frame frame_{};
    Frame last_frame_{};

    PROPERTY(bool, enabled, override)
    PROPERTY(usize, point_grab_idx, override)
    PROPERTY(usize, line_grab_idx, override)
    GET_SET_PROPERTY(Vec2, mouse_pos, override)
    PROPERTY(std::optional<usize>, drag_idx, override)

public:
    explicit PendulumViewModelImpl(Simulator& simulator)
        : simulator_(simulator)
        , point_grab_idx_(NO_GRAB_IDX)
        , line_grab_idx_(NO_GRAB_IDX) {}

    $_GRAB_NORM_SET_IMPL(bool, enabled)
    $_GRAB_NORM_SET_IMPL(usize, point_grab_idx)
    $_GRAB_NORM_SET_IMPL(usize, line_grab_idx)
    $_GRAB_NORM_SET_IMPL(std::optional<usize>, drag_idx)

    $_COLLECTION_PARTIAL_IMPL(Point, point)
    $_COLLECTION_PARTIAL_IMPL(Line, line)

    usize add_point(const Vec2 position, const double inverse_mass) override {
        const usize idx = frame_.add_point(position, inverse_mass);
        set_point_grab_idx(idx);
        return idx;
    }

    usize add_line(const usize p1_idx, const usize p2_idx) override {
        const usize idx = frame_.add_line(p1_idx, p2_idx);
        set_line_grab_idx(idx);
        return idx;
    }

    void replace_params(const SimulationParams& params) override {
        simulator_.set_params(params);
    }

    void replace_frame(const Frame& frame) override {
        grab_normalize();
        last_frame_ = frame;
        frame_ = frame;
    }

    bool move_point(const usize idx, const Vec2 position) override {
        return frame_.move_point(idx, position);
    }

    void update(const double dt) override {
        if (enabled_) {
            simulator_.update(dt, frame_, last_frame_, drag_idx_, mouse_pos_);
        }
    }

private:
    void grab_normalize() {
        if (enabled_ || !frame_.contains_point(point_grab_idx_)) {
            point_grab_idx_ = NO_GRAB_IDX;
        }
        if (enabled_ || !frame_.contains_line(line_grab_idx_)) {
            line_grab_idx_ = NO_GRAB_IDX;
        }
        if (drag_idx_.has_value() && !frame_.contains_point(drag_idx_.value())) {
            drag_idx_.reset();
        }
    }
};
