module;

#include <cmath>
#include <optional>

export module model.dynamics.external_pull;

import model.math.vec2;
import model.scene.point;
import model.scene.scene;
import utils.ints;

constexpr double SPRING_RATE = 30.0;
constexpr double ANCHOR_DRAG_FACTOR = 0.3;
constexpr double ANCHOR_DRAG_FACTOR_REFERENCE_TPS = 480.0;

export struct Pull final {
    usize point_idx;
    Vec2 target;
};

static Point* pulled_point(Scene& scene, const std::optional<Pull>& pull) {
    return pull.has_value() && scene.contains_point(pull->point_idx) ? &scene.point(pull->point_idx) : nullptr;
}

export namespace external_pull {

    // A critically damped spring integrated implicitly. Moving the point straight to the target
    // turns the rods' resistance into velocity and launches the point when it is released.
    void before_move(Scene& scene, const std::optional<Pull>& pull, const double dt) {
        Point* point = pulled_point(scene, pull);
        if (!point || point->inverse_mass() == 0) return;

        const double step = SPRING_RATE * dt;
        const Vec2 spring_shift = step * step * (pull->target - point->position());
        point->set_last_shift((point->last_shift() + spring_shift) / (1.0 + 2.0 * step + step * step));
    }

    void after_move(Scene& scene, const std::optional<Pull>& pull, const double dt) {
        Point* anchor = pulled_point(scene, pull);
        if (!anchor || anchor->inverse_mass() != 0) return;

        const double factor = 1.0 - std::pow(1.0 - ANCHOR_DRAG_FACTOR, dt * ANCHOR_DRAG_FACTOR_REFERENCE_TPS);
        anchor->add_position(factor * (pull->target - anchor->position()));
    }

}
