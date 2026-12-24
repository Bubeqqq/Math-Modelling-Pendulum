module;

#include "utils/macros.hpp"

export module service.pendulum_vm;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.pin;
import utils.vector_map;

export constexpr usize NO_GRAB_IDX = ~usize{};

export class PendulumViewModel : public PinObject {
public:
    GET virtual const VectorMap<Point>& points() const = 0;
    GET virtual const VectorMap<Line>& lines() const = 0;

    GET virtual bool contains_point(usize p_idx) const = 0;
    GET virtual bool contains_line(usize l_idx) const = 0;

    virtual usize add_point(Vec2 position, double inverse_mass) = 0;
    virtual usize add_line(usize p1_idx, usize p2_idx) = 0;

    virtual bool remove_point(usize p_idx) = 0;
    virtual bool remove_line(usize l_idx) = 0;

    GET virtual bool enabled() const = 0;
    virtual void set_enabled(bool value) = 0;

    GET virtual usize point_grab_idx() const = 0;
    virtual void set_point_grab_idx(usize value) = 0;

    GET virtual usize line_grab_idx() const = 0;
    virtual void set_line_grab_idx(usize value) = 0;

    virtual void update(double dt) = 0;
};
