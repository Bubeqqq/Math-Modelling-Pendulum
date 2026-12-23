module;

#include <functional>
#include <ranges>

#include "utils/macros.hpp"

export module model.frame;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.vector_map;

export class Frame final {
    VectorMap<Point> points_{};
    VectorMap<Line> lines_{};

public:
    explicit Frame() = default;

    TEMPLATE_GET_TWICE((VectorMap<Point>& points()), ({ return points_; }))
    TEMPLATE_GET_TWICE((VectorMap<Line>& lines()), ({ return lines_; }))

    usize add_point(const Vec2 position, const Vec2 velocity, const double inverse_mass) {
        return points_.add(Point(position, velocity, inverse_mass));
    }

    bool remove_point(const usize idx) {
        return points_.remove(idx);
    }

    usize add_line(const usize p1_idx, const usize p2_idx, const double bounciness) {
        return lines_.add(Line(p1_idx, p2_idx, bounciness, points_));
    }

    bool remove_line(const usize idx) {
        return lines_.remove(idx);
    }

    void for_each_point(const std::function<void(usize, Point&)>& func) {
        for (const usize idx: points_ | std::views::keys) {
            func(idx, points_[idx]);
        }
    }

    void for_each_line(const std::function<void(usize, Line&)>& func) {
        for (const usize idx: lines_ | std::views::keys) {
            func(idx, lines_[idx]);
        }
    }

    void for_each_two_points(const std::function<void(usize, Point&, usize, Point&)>& func) {
        for (const usize p1_idx: points_ | std::views::keys) {
            for (const usize p2_idx: points_ | std::views::keys) {
                if (p1_idx < p2_idx) {
                    func(p1_idx, points_[p1_idx], p2_idx, points_[p2_idx]);
                }
            }
        }
    }

    void for_each_point_and_line(const std::function<void(usize, Point&, usize, Line&)>& func) {
        for (const usize p_idx: points_ | std::views::keys) {
            for (const usize l_idx: lines_ | std::views::keys) {
                func(p_idx, points_[p_idx], l_idx, lines_[l_idx]);
            }
        }
    }

    void for_each_point_update(Frame& previous, const std::function<void(usize, Point&, Point&)>& func) {
        for (const usize idx: points_ | std::views::keys) {
            if (previous.points_.contains_key(idx)) {
                func(idx, points_[idx], previous.points_[idx]);
            }
        }
    }
};
