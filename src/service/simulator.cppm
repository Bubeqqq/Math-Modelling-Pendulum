module;

#include <optional>

#include "utils/macros.hpp"

export module service.simulator;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.pin;
import utils.vector_map;

export class Simulator : public PinObject {
public:
    GET virtual const VectorMap<Point>& points() const = 0;
    GET virtual const VectorMap<Line>& lines() const = 0;

    virtual usize add_point(Vec2 position, Vec2 velocity, double inverse_mass) = 0;
    virtual bool remove_point(usize idx) = 0;

    virtual usize add_line(usize p1_idx, usize p2_idx, double bounciness) = 0;
    virtual bool remove_line(usize idx) = 0;

    virtual void update(double dt, std::optional<usize> optional_grab_idx, Vec2 mouse_pos) = 0;
};
