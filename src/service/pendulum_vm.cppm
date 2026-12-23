module;

#include <optional>

#include "utils/macros.hpp"

export module service.pendulum_vm;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.pin;
import utils.vector_map;

export class PendulumViewModel : public PinObject {
public:
    GET virtual const VectorMap<Point>& points() const = 0;
    GET virtual const VectorMap<Line>& lines() const = 0;

    GET virtual Vec2 mouse_pos() const = 0;
    GET virtual std::optional<usize> grab_idx() const = 0;
    GET virtual double simulation_speed() const = 0;

    virtual void set_mouse_pos(Vec2 value) = 0;
    virtual void set_grab_idx(std::optional<usize> value) = 0;
    virtual void set_simulation_speed(double value) = 0;

    virtual usize add_point(Vec2 position, Vec2 velocity, double inverse_mass) = 0;
    virtual bool remove_point(usize p_idx) = 0;

    virtual usize add_line(usize p1_idx, usize p2_idx, double bounciness) = 0;
    virtual bool remove_line(usize l_idx) = 0;

    virtual void update(double dt) = 0;
};
