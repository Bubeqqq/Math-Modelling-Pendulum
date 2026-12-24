module;

#include <algorithm>
#include <ranges>
#include <vector>

#include "utils/macros.hpp"

export module model.frame;

import model.line;
import model.point;
import model.vec2;
import utils.ints;
import utils.process;
import utils.vector_map;

export class Frame final {
    VectorMap<Point> points_{};
    VectorMap<Line> lines_{};

public:
    explicit Frame() = default;

    TEMPLATE_GET_TWICE((VectorMap<Point>& points()), ({ return points_; }))
    TEMPLATE_GET_TWICE((VectorMap<Line>& lines()), ({ return lines_; }))

    GET bool contains_point(const usize p_idx) const {
        return points_.contains_key(p_idx);
    }

    GET bool contains_line(const usize l_idx) const {
        return lines_.contains_key(l_idx);
    }

    usize add_point(const Vec2 position, const double inverse_mass) {
        return points_.add(Point(position, inverse_mass));
    }

    usize add_line(const usize p1_idx, const usize p2_idx) {
        process::assert(p1_idx != p2_idx, "A line must connect two different points.");
        process::assert(contains_point(p1_idx), "Invalid reference: p1_idx.");
        process::assert(contains_point(p2_idx), "Invalid reference: p2_idx.");

        process::assert(std::ranges::none_of(lines_ | std::views::values, [p1_idx, p2_idx](const Line& line) {
            return line.contains(p1_idx) && line.contains(p2_idx);
        }), "A line between these two points already exists.");

        return lines_.add(Line(p1_idx, p2_idx, points_));
    }

    bool remove_point(const usize p_idx) {
        if (!contains_point(p_idx)) {
            return false;
        }

        std::vector<usize> lines_to_remove;
        for (const usize l_idx : lines_ | std::views::keys) {
            if (lines_[l_idx].contains(p_idx)) {
                lines_to_remove.push_back(l_idx);
            }
        }

        for (const usize l_idx : lines_to_remove) {
            remove_line(l_idx);
        }

        points_.remove(p_idx);
        return true;
    }

    bool move_point(const usize p_idx, const Vec2 position) {
        if (!contains_point(p_idx)) {
            return false;
        }

        points_[p_idx].set_position(position);
        return true;
    }

    bool remove_line(const usize l_idx) {
        return lines_.remove(l_idx);
    }
};
