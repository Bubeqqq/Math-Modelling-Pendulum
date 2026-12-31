module;

#include <cmath>

export module model.dynamics.integrator;

import model.dynamics.simulation_params;
import model.math.vec2;
import model.scene.point;
import model.stepping.memory_point;
import model.stepping.step_start;

// Velocity Verlet: gravity is split into two half kicks, one before the points move
// and one after the constraints have been applied.
export namespace integrator {

    Vec2 half_gravity_kick(const SimulationParams& params, const double dt) {
        return 0.5 * params.gravity * dt * Vec2::down();
    }

    void move_points(const StepStart& step_start, const SimulationParams& params, const double dt) {
        const double air_resistance = std::exp(-params.damping * dt);
        const Vec2 kick = half_gravity_kick(params, dt);

        for (const MemoryPoint& memory : step_start.points()) {
            Point& point = memory.point();
            if (point.inverse_mass() == 0) {
                point.set_velocity(Vec2::zero());
                continue;
            }

            point.set_velocity(point.velocity() * air_resistance + kick);
            point.add_position(point.velocity() * dt);
        }
    }

    // When the constraints could not be met, the correction is not real motion: turning it into velocity
    // would launch the points, so they keep the velocity they had and only the velocity solver adjusts it.
    void update_velocities(const StepStart& step_start, const SimulationParams& params, const double dt, const bool converged) {
        const Vec2 kick = half_gravity_kick(params, dt);

        for (const MemoryPoint& memory : step_start.points()) {
            Point& point = memory.point();
            const Vec2 travelled = (point.position() - memory.last_position()) / dt;

            if (point.inverse_mass() == 0) {
                point.set_velocity(travelled);
            } else {
                point.set_velocity((converged ? travelled : point.velocity()) + kick);
            }
        }
    }

}
