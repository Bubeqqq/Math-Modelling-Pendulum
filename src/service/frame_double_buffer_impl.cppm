module;

#include <optional>

#include "utils/macros.hpp"
#include <utility>

export module service.frame_double_buffer_impl;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.vector_map;
import model.frame;
import utils.pin;
import service.frame_double_buffer;

export class FrameDoubleBufferImpl : public FrameDoubleBuffer {
private:
    FIELD(Frame, frame);
    FIELD(Frame, last_frame);
public:

    explicit FrameDoubleBufferImpl() = default;

    void push(Frame new_frame) override{
        last_frame_ = std::move(frame_);
        frame_ = std::move(new_frame);
    }
        
    GET const VectorMap<Point>& points() const override {
        return frame_.points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame_.lines();
    }

    GET const Frame& frame() const override{
        return frame_;
    }

    GET const Frame& last_frame() const override{
        return last_frame_;
    }

    GET Frame& frame() override{
        return frame_;
    }

    GET Frame& last_frame() override{
        return last_frame_;
    }

    usize add_point(const Vec2 position, const Vec2 velocity, const double inverse_mass) override {
        return frame_.add_point(position, velocity, inverse_mass);
    }
    bool remove_point(const usize idx) override {
        return frame_.remove_point(idx);
    }
    usize add_line(const usize p1_idx, const usize p2_idx, const double bounciness) override {
        return frame_.add_line(p1_idx, p2_idx, bounciness);
    }
    bool remove_line(const usize idx) override {
        return frame_.remove_line(idx);
    }
};
