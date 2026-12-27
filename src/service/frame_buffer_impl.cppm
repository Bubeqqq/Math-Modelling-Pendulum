module;

#include <utility>
#include <new>

#include "utils/macros.hpp"

export module service.frame_buffer_impl;

import model.frame;
import model.line;
import model.point;
import model.vec2;
import service.frame_buffer;
import utils.ints;
import utils.vector_map;

export class FrameDoubleBufferImpl : public FrameBuffer {
    Frame frame_{};
    Frame last_frame_{};

public:
    explicit FrameDoubleBufferImpl() = default;

    TEMPLATE_GET_TWICE((Frame& frame()), ({ return frame_; }), override)
    TEMPLATE_GET_TWICE((Frame& last_frame()), ({ return last_frame_; }), override)

    GET const VectorMap<Point>& points() const override {
        return frame_.points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame_.lines();
    }

    bool contains_point(const usize idx) const override {
        return frame_.contains_point(idx);
    }
    bool contains_line(const usize idx) const override {
        return frame_.contains_line(idx);
    }

    usize add_point(const Vec2 position, const double inverse_mass) override {
        return frame_.add_point(position, inverse_mass);
    }
    usize add_line(const usize p1_idx, const usize p2_idx) override {
        return frame_.add_line(p1_idx, p2_idx);
    }

    bool remove_point(const usize idx) override {
        return frame_.remove_point(idx);
    }
    bool remove_line(const usize idx) override {
        return frame_.remove_line(idx);
    }

    bool move_point(usize idx, Vec2 position) override {
        return frame_.move_point(idx, position);
    }

    void push(Frame new_frame) override {
        last_frame_ = std::move(frame_);
        frame_ = std::move(new_frame);
    }

    void set_new_frame(Frame new_frame) override {
        last_frame_ = new_frame;
        frame_ = std::move(new_frame);
    }
};
