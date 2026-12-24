import gui.view_layout;
import service.pendulum_vm_impl;
import service.simulator_impl;
import service.frame_double_buffer_impl;

int main() {
    auto simulator = SimulatorImpl();
    auto double_buffer = FrameDoubleBufferImpl();
    auto view_model = PendulumViewModelImpl(simulator, double_buffer);
    auto app_view = AppViewLayout(view_model);

    app_view.show_window();
    return 0;
}
