#include <functional>

import data.params;
import data.presets;
import gui.view_layout;
import gui.run;
import gui.camera;
import model.structs;
import service.pendulum_vm_impl;
import service.simulator_impl;

int main() {
    const std::vector<SimulationPreset>& presets = presets::all();
    const EditorParams& edt_params = params::editor_default();
    const SimulationParams& sim_params = params::simulation_default();

    auto simulator = SimulatorImpl(sim_params);
    auto view_model = PendulumViewModelImpl(simulator);
    
    auto camera = Camera();
    auto app_view = AppViewLayout(view_model, camera, presets, edt_params, sim_params);

    run_window(1280, 720, "Pendulum Simulator", [&] {
        app_view.show_window();
    });

    return 0;
}
