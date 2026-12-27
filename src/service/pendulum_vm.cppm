module;

#include <optional>

#include "utils/macros.hpp"
#include "model/simulation_params.hpp"

export module service.pendulum_vm;

import model.line;
import model.frame;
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

    GET virtual bool contains_point(usize idx) const = 0;
    GET virtual bool contains_line(usize idx) const = 0;

    virtual usize add_point(Vec2 position, double inverse_mass) = 0;
    virtual usize add_line(usize p1_idx, usize p2_idx) = 0;

    virtual bool move_point(usize idx, Vec2 position) = 0;

    virtual bool remove_point(usize idx) = 0;
    virtual bool remove_line(usize idx) = 0;

    GET virtual bool enabled() const = 0;
    virtual void set_enabled(bool value) = 0;

    GET virtual usize point_grab_idx() const = 0;
    virtual void set_point_grab_idx(usize value) = 0;

    GET virtual usize line_grab_idx() const = 0;
    virtual void set_line_grab_idx(usize value) = 0;

    GET virtual Vec2 mouse_pos() const = 0;
    virtual void set_mouse_pos(Vec2 value) = 0;

    GET virtual std::optional<usize> drag_idx() const = 0;
    virtual void set_drag_idx(std::optional<usize> value) = 0;

    virtual void set_params(const SimulatorParams params) = 0;

    virtual void set_frame(Frame frame) = 0;

    virtual void update(double dt) = 0;
};
