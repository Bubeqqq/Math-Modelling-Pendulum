module;

#include "utils/macros.hpp"

export module service.settings;

import model.dynamics.simulation_params;
import model.stepping.time_params;
import utils.pin;

export class SimulationSettings final : public PinObject {
    const SimulationParams default_physics_;
    const TimeParams default_time_;

    GET_SET_PROPERTY(SimulationParams, physics)
    GET_SET_PROPERTY(TimeParams, time)

public:
    explicit SimulationSettings(const SimulationParams& physics, const TimeParams& time)
        : default_physics_(physics)
        , default_time_(time)
        , physics_(physics)
        , time_(time) {}

    void restore_default_physics() {
        physics_ = default_physics_;
    }

    void restore_default_time() {
        time_ = default_time_;
    }
};
