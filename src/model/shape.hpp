#pragma once

#include <algorithm>
#include <memory>
#include <vector>

#include "line.hpp"
#include "point.hpp"
#include "vec2.hpp"

class Shape final {
    std::vector<std::unique_ptr<Point>> points_;
    std::vector<std::unique_ptr<Line>> lines_;

public:
    explicit Shape() = default;

    Point* attach_point(Point* parent, const Vec2& point) {
        points_.push_back(std::make_unique<Point>(point));
        Point* new_point_ptr = points_.back().get();

        if (parent && std::ranges::contains(points_, parent, &std::unique_ptr<Point>::get)) {
            lines_.push_back(std::make_unique<Line>(*parent, *new_point_ptr));
        }

        return new_point_ptr;
    }
};
