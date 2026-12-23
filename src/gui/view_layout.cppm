module;

#include <iostream>

export module gui.view_layout;

import service.pendulum_vm;
import utils.pin;
import utils.process;

export class AppViewLayout final : public PinObject {
    PendulumViewModel& view_model_;

public:
    explicit AppViewLayout(PendulumViewModel& view_model)
        : view_model_(view_model) {}

    void show_window() {
        std::cout << "Show window here" << std::endl;
    }
};
