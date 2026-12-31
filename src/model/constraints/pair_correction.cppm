module;

export module model.constraints.pair_correction;

import model.math.vec2;
import model.scene.point;

// Both functions move p1 along `direction` and p2 against it, split so that the lighter point moves more.
export namespace pair_correction {

    void shift_positions(Point& p1, Point& p2, const Vec2 direction, const double amount) {
        const double w1 = p1.inverse_mass();
        const double w2 = p2.inverse_mass();
        const double w_sum = w1 + w2;
        if (w_sum == 0.0) return;

        p1.add_position(direction * amount * w1 / w_sum);
        p2.subtract_position(direction * amount * w2 / w_sum);
    }

    void shift_velocities(Point& p1, Point& p2, const Vec2 direction, const double amount) {
        const double w1 = p1.inverse_mass();
        const double w2 = p2.inverse_mass();
        const double w_sum = w1 + w2;
        if (w_sum == 0.0) return;

        p1.add_velocity(direction * amount * w1 / w_sum);
        p2.subtract_velocity(direction * amount * w2 / w_sum);
    }

    // Returns the removed relative speed (positive: the points were moving apart).
    double remove_relative_velocity(Point& p1, Point& p2, const Vec2 direction) {
        if (p1.inverse_mass() + p2.inverse_mass() == 0.0) return 0.0;

        const double relative_speed = (p2.velocity() - p1.velocity()).dot(direction);
        shift_velocities(p1, p2, direction, relative_speed);
        return relative_speed;
    }

}
