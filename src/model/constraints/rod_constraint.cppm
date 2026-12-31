module;

#include <cmath>

export module model.constraints.rod_constraint;

import model.constraints.pair_correction;
import model.math.vec2;
import model.scene.point;
import model.stepping.memory_point;
import utils.epsilon;

export class RodConstraint final {
    Point& p1_;
    Point& p2_;
    Vec2 last_direction_;
    double length_;
    double shake_min_alignment_cos_;

public:
    explicit RodConstraint(const MemoryPoint& m1, const MemoryPoint& m2, const double length, const double shake_min_alignment_cos)
        : p1_(m1.point())
        , p2_(m2.point())
        , last_direction_(m2.last_position() - m1.last_position())
        , length_(length)
        , shake_min_alignment_cos_(shake_min_alignment_cos) {}

    // SHAKE: corrects along the rod's direction from the start of the step, which keeps the energy.
    // The current direction is the fallback when the rod turned too far for that to work.
    // Returns the relative length error before the correction.
    double correct_position() {
        if (p1_.inverse_mass() + p2_.inverse_mass() == 0.0) return 0.0;

        const Vec2 p1_to_p2 = p2_.position() - p1_.position();
        const double distance = p1_to_p2.length();
        const double error = std::abs(distance - length_) / length_;
        const double alignment = p1_to_p2.dot(last_direction_);

        if (alignment > shake_min_alignment_cos_ * distance * last_direction_.length()) {
            const double w_sum = p1_.inverse_mass() + p2_.inverse_mass();
            const double lambda = (p1_to_p2.dot(p1_to_p2) - length_ * length_) / (2.0 * w_sum * alignment);
            p1_.add_position(last_direction_ * (lambda * p1_.inverse_mass()));
            p2_.subtract_position(last_direction_ * (lambda * p2_.inverse_mass()));
        } else if (distance >= EPSILON) {
            pair_correction::shift_positions(p1_, p2_, p1_to_p2 / distance, distance - length_);
        }

        return error;
    }

    // RATTLE: removes the relative velocity along the rod. Returns the removed speed.
    double correct_velocity() {
        const Vec2 p1_to_p2 = p2_.position() - p1_.position();
        const double distance = p1_to_p2.length();
        if (distance < EPSILON) return 0.0;

        return std::abs(pair_correction::remove_relative_velocity(p1_, p2_, p1_to_p2 / distance));
    }
};
