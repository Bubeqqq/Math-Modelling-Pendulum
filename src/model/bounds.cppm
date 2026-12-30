module;

#include <algorithm>

#include "utils/macros.hpp"

export module model.bounds;

import model.vec2;

export struct Bounds final {
    Vec2 min;
    Vec2 max;

    GET constexpr Vec2 size() const noexcept {
        return max - min;
    }

    GET constexpr Vec2 center() const noexcept {
        return (min + max) / 2.0;
    }

    void include(const Vec2 point) {
        min = Vec2(std::min(min.x, point.x), std::min(min.y, point.y));
        max = Vec2(std::max(max.x, point.x), std::max(max.y, point.y));
    }
};
