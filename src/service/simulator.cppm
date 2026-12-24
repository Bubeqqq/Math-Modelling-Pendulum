module;

#include <optional>

#include "model/simulation_params.hpp"

export module service.simulator;

import model.frame;
import model.vec2;
import utils.ints;
import utils.pin;

export class Simulator : public PinObject {
public:
    virtual void update(
        double dt,
        Frame& frame,
        Frame& last_frame,
        std::optional<usize> drag_idx, Vec2 mouse_pos
    ) = 0;

    virtual void set_params(const SimulatorParams params) = 0;
};
