module;

#include <algorithm>

#include "utils/macros.hpp"

export module model.scene.point;

import model.math.vec2;
import utils.epsilon;

export class Point final {
    PROPERTY(Vec2, position)
    GET_SET_PROPERTY(Vec2, velocity)
    PROPERTY(double, mass)
    GET_SET_PROPERTY(bool, fixed)

public:
    static constexpr double RADIUS = 0.08;

    explicit Point(const Vec2 position, const double mass, const bool fixed)
        : position_(position)
        , velocity_(Vec2::zero())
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
        velocity_ = Vec2::zero();
    }

    void add_position(const Vec2 delta_position) {
        position_ += delta_position;
    }

    void subtract_position(const Vec2 delta_position) {
        position_ -= delta_position;
    }

    void add_velocity(const Vec2 delta_velocity) {
        velocity_ += delta_velocity;
    }

    void subtract_velocity(const Vec2 delta_velocity) {
        velocity_ -= delta_velocity;
    }
};
