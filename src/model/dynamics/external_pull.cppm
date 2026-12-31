module;

#include <cmath>
#include <optional>

export module model.dynamics.external_pull;

import model.math.vec2;
import model.scene.point;
import model.scene.scene;
import utils.ints;

// A point dragged during the simulation is pulled towards the target; a fixed point is moved there.
export struct Pull final {
    usize point_idx;
    Vec2 target;
};

static Point* pulled_point(Scene& scene, const std::optional<Pull>& pull) {
    return pull.has_value() && scene.contains_point(pull->point_idx) ? &scene.point(pull->point_idx) : nullptr;
}

export namespace external_pull {

    // A critically damped spring between a movable point and the target, integrated implicitly so that
    // it stays stable at any TPS. Moving the point directly would feed it unbounded energy whenever the
    // rods keep it away from the target.
    void before_move(Scene& scene, const std::optional<Pull>& pull, const double rate, const double dt) {
        Point* point = pulled_point(scene, pull);
        if (!point || point->inverse_mass() == 0) return;

        const Vec2 spring_kick = rate * rate * dt * (pull->target - point->position());
        point->set_velocity((point->velocity() + spring_kick) / (1.0 + 2.0 * rate * dt + rate * rate * dt * dt));
    }

    void after_move(Scene& scene, const std::optional<Pull>& pull, const double rate, const double dt) {
        Point* anchor = pulled_point(scene, pull);
        if (!anchor || anchor->inverse_mass() != 0) return;

        const double factor = 1.0 - std::exp(-rate * dt);
        anchor->add_position(factor * (pull->target - anchor->position()));
    }

    double speed(const Scene& scene, const std::optional<Pull>& pull, const double rate) {
        if (!pull.has_value() || !scene.contains_point(pull->point_idx)) return 0.0;
        return rate * (pull->target - scene.point(pull->point_idx).position()).length();
    }

}
