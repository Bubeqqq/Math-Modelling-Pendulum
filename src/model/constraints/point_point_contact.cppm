module;

#include <cmath>

export module model.constraints.point_point_contact;

import model.constraints.pair_correction;
import model.math.vec2;
import model.scene.point;
import utils.epsilon;

export class PointPointContact final {
    Point& p1_;
    Point& p2_;
    double distance_;
    double touching_distance_;

public:
    explicit PointPointContact(Point& p1, Point& p2, const double distance, const double tolerance_ratio)
        : p1_(p1)
        , p2_(p2)
        , distance_(distance)
        , touching_distance_(distance * (1.0 + tolerance_ratio)) {}

    // Returns the overlap before the correction, relative to the contact distance.
    double correct_position() {
        const Vec2 p1_to_p2 = p2_.position() - p1_.position();
        const double distance = p1_to_p2.length();
        if (distance >= distance_ || p1_.inverse_mass() + p2_.inverse_mass() == 0.0) return 0.0;

        // Coincident points have no direction between them, so pick an arbitrary one.
        const Vec2 direction = distance > EPSILON ? p1_to_p2 / distance : Vec2::right();
        pair_correction::shift_positions(p1_, p2_, direction, distance - distance_);
        return (distance_ - distance) / distance_;
    }

    // Removes the approaching velocity of touching points. Returns the removed speed.
    double correct_velocity() {
        const Vec2 p1_to_p2 = p2_.position() - p1_.position();
        const double distance = p1_to_p2.length();
        if (distance < EPSILON || distance > touching_distance_) return 0.0;

        const Vec2 direction = p1_to_p2 / distance;
        if ((p2_.velocity() - p1_.velocity()).dot(direction) >= 0.0) return 0.0;

        return std::abs(pair_correction::remove_relative_velocity(p1_, p2_, direction));
    }
};
