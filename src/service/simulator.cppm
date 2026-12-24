module;

#include "utils/macros.hpp"

export module service.simulator;

import model.frame;
import utils.pin;

export class Simulator : public PinObject {
public:
    GET virtual Frame& frame() = 0;
    virtual void update(double dt) = 0;
};
