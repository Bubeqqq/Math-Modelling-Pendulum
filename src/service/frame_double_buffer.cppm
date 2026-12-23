module;

#include <optional>

#include "utils/macros.hpp"

export module service.frame_double_buffer;

import model.line;
import model.point;
import model.vec2;
import model.frame;
import utils.ints;
import utils.pin;
import utils.vector_map;

export class FrameDoubleBuffer : public PinObject {
public:

    GET virtual const Frame& frame() const = 0;
    GET virtual const Frame& last_frame() const = 0;

    GET virtual Frame& frame() = 0;
    GET virtual Frame& last_frame() = 0;

    GET virtual const VectorMap<Point>& points() const = 0;
    GET virtual const VectorMap<Line>& lines() const = 0;

    virtual usize add_point(Vec2 position, Vec2 velocity, double inverse_mass) = 0;
    virtual bool remove_point(usize idx) = 0;

    virtual usize add_line(usize p1_idx, usize p2_idx, double bounciness) = 0;
    virtual bool remove_line(usize idx) = 0;

    virtual void push(Frame new_frame) = 0;
};
