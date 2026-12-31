#include <functional>

import data.params;
import data.presets;
import gui.app_view;
import lib.run;
import lib.window;
import model.view.camera;
import service.drag;
import service.scene_editing;
import service.session;
import service.settings;
import viewmodel.app;

int main() {
    auto settings = SimulationSettings(params::simulation_default(), params::time_default());
    auto session = SimulationSession(settings, params::physics_limits());
    auto editing = SceneEditing(session);
    auto drag = DragService(session, editing);
    auto camera = Camera(CameraSettings {
        .home_area = params::home_view(),
        .zoom_step = 1.1,
        .min_scale = 1.0,
        .max_scale = 5000.0,
        .home_margin = 20.0,
    });

    session.load_preset(presets::all().front());

    auto app_view_model = AppViewModel(session, settings, editing, drag, camera, presets::all(), params::editor_default());
    auto app_view = AppView(app_view_model);

    const WindowSettings window_settings {
        .title = "Pendulum Simulator",
        .width = 1280,
        .height = 720,
        .min_width = 1100,
        .min_height = 650,
        .min_aspect_ratio = 1.0,
        .max_aspect_ratio = 2.5,
    };

    run_window(window_settings, [&](const double dt) {
        app_view_model.update(dt);
        app_view.show(dt);
    });

    return 0;
}
