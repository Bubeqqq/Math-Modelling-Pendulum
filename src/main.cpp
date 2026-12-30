#include <functional>

import data.params;
import data.presets;
import gui.app_view;
import gui.run;
import model.camera;
import service.editor;
import service.pendulum_vm;
import service.simulator;

int main() {
    auto simulator = Simulator(params::simulation_default(), params::time_default());
    auto view_model = PendulumViewModel(simulator);
    auto editor = Editor(view_model, params::editor_default());
    auto camera = Camera();

    auto app_view = AppView(
        view_model,
        editor,
        camera,
        presets::all(),
        params::simulation_default(),
        params::time_default()
    );

    run_window(1280, 720, "Pendulum Simulator", [&](const double dt) {
        view_model.update(dt);
        app_view.show(dt);
    });

    return 0;
}
