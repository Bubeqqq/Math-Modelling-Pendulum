module;

#include "utils/macros.hpp"

export module model.point;

import model.vec2;

export class Point final {
    PROPERTY(Vec2, position)
    PROPERTY(Vec2, previous_position)
    GET_SET_PROPERTY(double, mass)
    GET_SET_PROPERTY(bool, fixed)

public:
    explicit Point(const Vec2 position, const double mass, const bool fixed)
        : position_(position)
        , previous_position_(position)
        , mass_(mass)
        , fixed_(fixed) {}

    GET double inverse_mass() const {
        return fixed_ ? 0.0 : 1.0 / mass_;
    }

    void set_position(const Vec2 position) {
        position_ = position;
        previous_position_ = position;
    }

    void remember_position() {
        previous_position_ = position_;
    }

    void add_position(const Vec2 delta_position) {
        position_ += delta_position;
    }

    void subtract_position(const Vec2 delta_position) {
        position_ -= delta_position;
    }
};
