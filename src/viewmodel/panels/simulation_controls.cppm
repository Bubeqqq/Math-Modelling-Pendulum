module;

#include "utils/macros.hpp"

export module viewmodel.panels.simulation_controls;

import model.simulation_state;
import service.session;
import utils.pin;

export class SimulationControlsViewModel final : public PinObject {
    SimulationSession& session_;

public:
    explicit SimulationControlsViewModel(SimulationSession& session)
        : session_(session) {}

    GET SimulationState state() const { return session_.state(); }

    void start() { session_.start(); }
    void pause() { session_.pause(); }
    void toggle() { session_.toggle(); }
    void stop() { session_.stop(); }
};
