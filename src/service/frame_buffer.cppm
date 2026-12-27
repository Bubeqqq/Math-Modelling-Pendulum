module;

#include "utils/macros.hpp"

export module service.frame_buffer;

import model.frame;
import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.pin;
import utils.vector_map;

export class FrameBuffer : public PinObject {
public:

    TEMPLATE_GET_TWICE((virtual Frame& frame()), (= 0;))
    TEMPLATE_GET_TWICE((virtual Frame& last_frame()), (= 0;))

    GET virtual const VectorMap<Point>& points() const = 0;
    GET virtual const VectorMap<Line>& lines() const = 0;

    virtual bool contains_point(usize p_idx) const = 0;
    virtual bool contains_line(usize l_idx) const = 0;

    virtual usize add_point(Vec2 position, double inverse_mass) = 0;
    virtual usize add_line(usize p1_idx, usize p2_idx) = 0;

    virtual bool remove_point(usize idx) = 0;
    virtual bool remove_line(usize idx) = 0;

    virtual bool move_point(usize idx, Vec2 position) = 0;

    virtual void push(Frame new_frame) = 0;

    virtual void set_new_frame(Frame new_frame) = 0;
};
