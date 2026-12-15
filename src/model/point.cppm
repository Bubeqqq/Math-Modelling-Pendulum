module;

#include "utils/macros.hpp"

export module model.point;

import model.vec2;

export class Point final {
    PROPERTY(Vec2, position)
    PROPERTY(Vec2, velocity)
    CONST_PROPERTY(double, inverse_mass) // 0.0 for fixed points

public:
    explicit Point(const Vec2& position, const Vec2& velocity, const double inverse_mass = 0.0)
        : position_(position)
        , velocity_(velocity)
        , inverse_mass_(inverse_mass) {}

    explicit Point(const Vec2& position, const double inverse_mass = 0.0)
        : Point(position, Vec2(), inverse_mass) {}

    void step(const double dt) {
        position_ += velocity_ * dt;
    }

    void add_position(const Vec2& delta_position) {
        position_ += delta_position;
    }

    void subtract_position(const Vec2& delta_position) {
        position_ -= delta_position;
    }

    void add_velocity(const Vec2& delta_velocity) {
        velocity_ += delta_velocity;
    }

    void bounce(const Vec2& normal, const double bounciness) {
        if (const double dot = velocity_.dot(normal); dot < 0.0) {
            velocity_ -= (1.0 + bounciness) * dot * normal;
        }
    }

    void copy_state_from(const Point &other) {
        position_ = other.position_;
        velocity_ = other.velocity_;
    }
};
