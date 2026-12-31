module;

#include "utils/macros.hpp"

export module viewmodel.panels.simulation_controls;

import model.dynamics.mechanics;
import model.simulation_state;
import service.session;
import service.settings;
import utils.pin;

export class SimulationControlsViewModel final : public PinObject {
    SimulationSession& session_;
    const SimulationSettings& settings_;

public:
    explicit SimulationControlsViewModel(SimulationSession& session, const SimulationSettings& settings)
        : session_(session)
        , settings_(settings) {}

    GET SimulationState state() const { return session_.state(); }

    GET MechanicalState mechanics() const {
        return measure_mechanics(session_.scene(), settings_.physics().gravity);
    }

    void start() { session_.start(); }
    void pause() { session_.pause(); }
    void toggle() { session_.toggle(); }
    void stop() { session_.stop(); }
};
