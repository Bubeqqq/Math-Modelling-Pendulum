module;

#include <algorithm>
#include <optional>
#include <ranges>
#include <vector>

#include "utils/macros.hpp"

export module model.frame;

import model.bounds;
import model.element;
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

    GET VectorMap<Point>& points() { return points_; }
    GET const VectorMap<Point>& points() const { return points_; }

    GET VectorMap<Line>& lines() { return lines_; }
    GET const VectorMap<Line>& lines() const { return lines_; }

    GET bool empty() const {
        return points_.empty();
    }

    GET bool contains_point(const usize p_idx) const {
        return points_.contains_key(p_idx);
    }

    GET bool contains_line(const usize l_idx) const {
        return lines_.contains_key(l_idx);
    }

    GET bool contains(const ElementRef element) const {
        return element.is_point() ? contains_point(element.idx) : contains_line(element.idx);
    }

    GET bool has_line_between(const usize p1_idx, const usize p2_idx) const {
        return std::ranges::any_of(lines_ | std::views::values, [p1_idx, p2_idx](const Line& line) {
            return line.connects(p1_idx, p2_idx);
        });
    }

    GET bool can_connect(const usize p1_idx, const usize p2_idx) const {
        return p1_idx != p2_idx
            && contains_point(p1_idx)
            && contains_point(p2_idx)
            && !has_line_between(p1_idx, p2_idx);
    }

    usize add_point(const Vec2 position, const double mass, const bool fixed) {
        return points_.add(Point(position, mass, fixed));
    }

    std::optional<usize> add_line(const usize p1_idx, const usize p2_idx) {
        if (!can_connect(p1_idx, p2_idx)) {
            return std::nullopt;
        }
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

    bool remove_line(const usize l_idx) {
        return lines_.remove(l_idx);
    }

    bool remove(const ElementRef element) {
        return element.is_point() ? remove_point(element.idx) : remove_line(element.idx);
    }

    void fit_lines_to_point(const usize p_idx) {
        for (Line& line : lines_ | std::views::values) {
            if (line.contains(p_idx)) {
                line.fit_to(points_);
            }
        }
    }

    GET std::optional<Bounds> bounds() const {
        std::optional<Bounds> result;
        for (const Point& point : points_ | std::views::values) {
            if (result.has_value()) {
                result->include(point.position());
            } else {
                result = Bounds{point.position(), point.position()};
            }
        }
        return result;
    }
};
