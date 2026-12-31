export module data.params;

import model.dynamics.simulation_params;
import model.math.bounds;
import model.math.vec2;
import model.stepping.limits;
import model.stepping.time_params;
import model.view.editor_params;

export namespace params {

    const Bounds& home_view() {
        static const Bounds X{{-4.5, -1.0}, {4.5, 4.5}};
        return X;
    }

    const EditorParams& editor_default() {
        static constexpr EditorParams X {
            .new_point_fixed = false,
            .auto_connect = true,
            .new_point_mass = 1.0,
        };
        return X;
    }

    const SimulationParams& simulation_default() {
        static constexpr SimulationParams X {
            .damping = 0.1,
            .gravity = 9.81,
        };
        return X;
    }

    const PhysicsLimits& physics_limits() {
        static constexpr PhysicsLimits X {
            .max_solver_iterations = 500,
            .position_tolerance_ratio = 3.0e-3,
            .velocity_tolerance_mps = 3.0e-3,
            .shake_min_alignment_cos = 0.5,
            .max_step_travel_to_contact_ratio = 0.5,
            .max_substeps = 32,
            .max_step_halvings = 4,
            .pull_rate_per_s = 30.0,
        };
        return X;
    }

    const TimeParams& time_default() {
        static constexpr TimeParams X {
            .speed = 1.0,
            .ticks_per_second = 480,
        };
        return X;
    }

}
