module;

#include <ranges>

#include "utils/macros.hpp"

export module model.dynamics.mechanics;

import model.math.vec2;
import model.scene.point;
import model.scene.scene;

export struct MechanicalState final {
    double kinetic_energy;
    double potential_energy;
    Vec2 momentum;

    GET double total_energy() const noexcept {
        return kinetic_energy + potential_energy;
    }
};

// Fixed points are not part of the moving system, so they are left out. Potential energy is measured from y = 0.
export MechanicalState measure_mechanics(const Scene& scene, const double gravity) {
    MechanicalState state{0.0, 0.0, Vec2::zero()};

    for (const Point& point : scene.points() | std::views::values) {
        if (point.fixed()) continue;

        const Vec2 velocity = point.velocity();
        state.kinetic_energy += 0.5 * point.mass() * velocity.dot(velocity);
        state.potential_energy += point.mass() * gravity * point.position().y;
        state.momentum += point.mass() * velocity;
    }
    return state;
}
