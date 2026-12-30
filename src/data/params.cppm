export module data.params;

import model.structs;

export namespace params {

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
            .damping = 0.4,
            .gravity = 981.0,
            .point_radius = 6.0,
            .line_width = 1.0,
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
