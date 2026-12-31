module;

#include "utils/macros.hpp"

export module model.stepping.memory_point;

import model.math.vec2;
import model.scene.point;

export class MemoryPoint final {
    Point& point_;
    CONST_PROPERTY(Vec2, last_position)

public:
    explicit MemoryPoint(Point& point)
        : point_(point)
        , last_position_(point.position()) {}

    GET Point& point() const noexcept {
        return point_;
    }
};
