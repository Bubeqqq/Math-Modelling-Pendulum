module;

#include <string>

export module model.structs;

import model.frame;
import utils.ints;

export struct EditorParams final {
    bool new_point_fixed;
    bool auto_connect;
    double new_point_mass;
};

export struct SimulationParams final {
    double damping;
    double gravity;
    double point_radius;
    double line_width;
};

export struct TimeParams final {
    double speed;
    u32 ticks_per_second;
};

export struct SimulationPreset final {
    std::string name;
    SimulationParams simulation_params;
    Frame frame;
};
