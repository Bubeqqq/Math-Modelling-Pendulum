module;

#include "utils/macros.hpp"

export module model.point;

import model.vec2;

export class Point final {
    PROPERTY(Vec2, position)
    CONST_PROPERTY(double, inverse_mass) // 0.0 for fixed points

public:
    explicit Point(const Vec2 position, const double inverse_mass = 0.0)
        : position_(position)
        , inverse_mass_(inverse_mass) {}

    void set_position(const Vec2 pos){
        position_ = pos;
    }

    void add_position(const Vec2 delta_position) {
        position_ += delta_position;
    }

    void subtract_position(const Vec2 delta_position) {
        position_ -= delta_position;
    }
};
