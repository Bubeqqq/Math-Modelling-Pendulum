#include "line.h"
#include "vec2.h"

class Point final {
    Vec2 position_;
    Vec2 velocity_;
    double inverse_mass_; // 0.0 for fixed points

public:
    explicit Point(const Vec2& position, const Vec2& velocity, double inverse_mass = 0.0)
        : position_(position)
        , velocity_(velocity)
        , inverse_mass_(inverse_mass) {}

    explicit Point(const Vec2& position, double inverse_mass = 0.0)
        : Point(position, Vec2(), inverse_mass) {}

    Vec2 position() const { return position_; }
    Vec2 velocity() const { return velocity_; }
    double inverse_mass() const { return inverse_mass_; }

    void step(double dt) {
        position_ += velocity_ * dt;
    }

    void add_position(const Vec2& delta_position) {
        position_ += delta_position;
    }

    void add_velocity(const Vec2& delta_velocity) {
        velocity_ += delta_velocity;
    }

    void bounce(const Vec2& normal, double bounciness) {
        double dot = velocity_.dot(normal);
        if (dot < 0.0) {
            velocity_ -= (1.0 + bounciness) * dot * normal;
        }
    }
};
