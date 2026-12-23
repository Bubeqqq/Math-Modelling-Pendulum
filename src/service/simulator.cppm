module;

#include <optional>

#include "utils/macros.hpp"

export module service.simulator;

import model.line;
import model.point;
import model.vec2;
import model.frame;
import utils.ints;
import utils.pin;
import utils.vector_map;

export class Simulator : public PinObject {
public:

    virtual void update(double dt, Frame& current_frame, Frame& last_frame, std::optional<usize> optional_grab_idx, Vec2 mouse_pos) = 0;
};
