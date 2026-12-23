import service.pendulum_vm_impl;
import service.simulator_impl;
import gui.view_layout;

int main() {
    auto simulator = SimulatorImpl();
    auto view_model = PendulumViewModelImpl(simulator);
    auto app_view = AppViewLayout(view_model);

    app_view.show_window();
    return 0;
}
