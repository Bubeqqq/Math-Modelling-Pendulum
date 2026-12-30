module;

#include <vector>

export module data.presets;

import data.params;
import model.frame;
import model.structs;
import model.vec2;

export namespace presets {

    const std::vector<SimulationPreset>& all() {
        static const std::vector X {
            SimulationPreset {
                .name = "Simple Pendulum",
                .simulation_params = params::simulation_default(),
                .frame = []() -> Frame {
                    Frame frame;
                    const auto p0 = frame.add_point(Vec2(300.0, 100.0), 1.0, true);
                    const auto p1 = frame.add_point(Vec2(450.0, 200.0), 1.0, false);
                    frame.add_line(p0, p1);
                    return frame;
                }(),
            },
            SimulationPreset {
                .name = "Double Pendulum",
                .simulation_params = params::simulation_default(),
                .frame = []() -> Frame {
                    Frame frame;
                    const auto p0 = frame.add_point(Vec2(300.0, 100.0), 1.0, true);
                    const auto p1 = frame.add_point(Vec2(420.0, 180.0), 1.0, false);
                    const auto p2 = frame.add_point(Vec2(500.0, 120.0), 1.0, false);
                    frame.add_line(p0, p1);
                    frame.add_line(p1, p2);
                    return frame;
                }(),
            }
        };
        return X;
    }

}
