module;

#include <string>

export module model.scene.simulation_preset;

import model.scene.scene;

export struct SimulationPreset final {
    std::string name;
    std::string description;
    Scene scene;
};
