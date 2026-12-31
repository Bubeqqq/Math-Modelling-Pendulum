export module data.params;

import model.dynamics.simulation_params;
import model.dynamics.time_params;
import model.math.bounds;
import model.math.vec2;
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

    const TimeParams& time_default() {
        static constexpr TimeParams X {
            .speed = 1.0,
            .ticks_per_second = 480,
        };
        return X;
    }

}
