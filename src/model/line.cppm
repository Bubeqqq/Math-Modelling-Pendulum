module;

#include "utils/macros.hpp"

export module model.line;

import model.vec2;
import model.point;
import utils.int;

export class Line final {
    PROPERTY(Point&, p1)
    PROPERTY(Point&, p2)
    CONST_PROPERTY(double, target_length)
    CONST_PROPERTY(double, bounciness)

public:
    explicit constexpr Line(Point &p1, Point &p2, const double bounciness = 0.0)
        : p1_(p1)
        , p2_(p2)
        , target_length_((p1.position() - p2.position()).length())
        , bounciness_(bounciness) {}

    void normalize() const {
        const Vec2 offset = p2_.position() - p1_.position();
        const Vec2 normal = offset.normalized();
        const Vec2 excess = normal * (offset.length() - target_length_);

        const double total_inverse_mass = p1_.inverse_mass() + p2_.inverse_mass();
        const double p1_ratio = p1_.inverse_mass() / total_inverse_mass;
        const double p2_ratio = p2_.inverse_mass() / total_inverse_mass;

        p1_.bounce(normal, bounciness_);
        p2_.bounce(-normal, bounciness_);

        p1_.add_position(-excess * p1_ratio);
        p2_.add_position(excess * p2_ratio);
    }

    bool contains(const Point& point) const {
        return &p1_ == &point || &p2_ == &point;
    }
};
