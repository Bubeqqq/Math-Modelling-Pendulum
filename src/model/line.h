#include "point.h"
#include "vec2.h"

class Line final {
    Point& p1_, p2_;
    const double target_length_;
    const double bounciness_;

public:
    explicit constexpr Line(Point& p1, Point& p2, double bounciness = 0.0)
        : p1_(p1)
        , p2_(p2)
        , target_length_((p1_.position() - p2_.position()).length())
        , bounciness_(bounciness) {}

    void normalize() {
        Vec2 offset = p2_.position() - p1_.position();
        Vec2 normal = offset.normalized();
        Vec2 excess = normal * (offset.length() - target_length_);

        double total_inverse_mass = p1_.inverse_mass + p2_.inverse_mass;
        double p1_ratio = p1_.inverse_mass / total_inverse_mass;
        double p2_ratio = p2_.inverse_mass / total_inverse_mass;

        p1_.bounce(normal, bounciness_);
        p2_.bounce(-normal, bounciness_);

        p1_.add_position(excess * p1_ratio);
        p2_.add_position(-excess * p2_ratio);
    }
};
