module;

#include <algorithm>

#include "utils/macros.hpp"

export module model.math.bounds;

import model.math.vec2;
import utils.process;

export class Bounds final {
    PROPERTY(Vec2, min)
    PROPERTY(Vec2, max)

public:
    explicit Bounds(const Vec2 min, const Vec2 max)
        : min_(min)
        , max_(max) {
        process::assert(min.x <= max.x && min.y <= max.y, "Bounds: min must not exceed max.");
    }

    GET Vec2 size() const noexcept {
        return max_ - min_;
    }

    GET Vec2 center() const noexcept {
        return (min_ + max_) / 2.0;
    }

    void include(const Vec2 point) {
        min_ = {std::min(min_.x, point.x), std::min(min_.y, point.y)};
        max_ = {std::max(max_.x, point.x), std::max(max_.y, point.y)};
    }
};
