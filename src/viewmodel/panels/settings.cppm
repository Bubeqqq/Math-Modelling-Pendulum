module;

#include "utils/macros.hpp"

export module viewmodel.panels.settings;

import model.dynamics.simulation_params;
import model.dynamics.time_params;
import service.settings;
import utils.pin;

export class SettingsViewModel final : public PinObject {
    SimulationSettings& settings_;

public:
    explicit SettingsViewModel(SimulationSettings& settings)
        : settings_(settings) {}

    GET TimeParams time() const { return settings_.time(); }
    void set_time(const TimeParams& time) { settings_.set_time(time); }
    void restore_default_time() { settings_.restore_default_time(); }

    GET SimulationParams physics() const { return settings_.physics(); }
    void set_physics(const SimulationParams& physics) { settings_.set_physics(physics); }
    void restore_default_physics() { settings_.restore_default_physics(); }
};
