module;

#include <algorithm>

#include "utils/macros.hpp"

export module model.scene.point;

import model.math.vec2;
import utils.epsilon;

export class Point final {
    PROPERTY(Vec2, position)
    PROPERTY(Vec2, previous_position)
    PROPERTY(double, mass)
    GET_SET_PROPERTY(bool, fixed)

public:
    static constexpr double RADIUS = 0.08;

    explicit Point(const Vec2 position, const double mass, const bool fixed)
        : position_(position)
        , previous_position_(position)
        , mass_(std::max(mass, EPSILON))
        , fixed_(fixed) {}

    void set_mass(const double mass) {
        mass_ = std::max(mass, EPSILON);
    }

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

    GET Vec2 last_shift() const {
        return position_ - previous_position_;
    }

    void set_last_shift(const Vec2 shift) {
        previous_position_ = position_ - shift;
    }

    void add_position(const Vec2 delta_position) {
        position_ += delta_position;
    }

    void subtract_position(const Vec2 delta_position) {
        position_ -= delta_position;
    }
};
