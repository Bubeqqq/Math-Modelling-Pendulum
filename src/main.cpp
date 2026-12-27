#include <functional>

import gui.view_layout;
import gui.run;
import gui.camera;
import service.frame_buffer_impl;
import service.pendulum_vm_impl;
import service.simulator_impl;

int main() {
    auto simulator = SimulatorImpl();
    auto double_buffer = FrameDoubleBufferImpl();
    auto view_model = PendulumViewModelImpl(simulator, double_buffer);
    
    auto camera = Camera();
    auto app_view = AppViewLayout(view_model, camera);

    run_window(1280, 720, "Pendulum Simulator", [&] {
        app_view.show_window();
    });

    return 0;
}
