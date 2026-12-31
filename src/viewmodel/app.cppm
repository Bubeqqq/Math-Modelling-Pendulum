module;

#include <vector>

#include "utils/macros.hpp"

export module viewmodel.app;

import model.math.vec2;
import model.scene.simulation_preset;
import model.view.camera;
import model.view.editor_params;
import service.drag;
import service.scene_editing;
import service.session;
import service.settings;
import utils.pin;
import viewmodel.canvas.grid;
import viewmodel.canvas.overlay;
import viewmodel.canvas.pointer;
import viewmodel.canvas.scene_drawing;
import viewmodel.canvas.viewport;
import viewmodel.panels.element_lists;
import viewmodel.panels.inspector;
import viewmodel.panels.presets;
import viewmodel.panels.settings;
import viewmodel.panels.simulation_controls;
import viewmodel.state.selection;
import viewmodel.state.tools;

export class AppViewModel final : public PinObject {
    SimulationSession& session_;
    DragService& drag_;

    SelectionState selection_;
    ToolsViewModel tools_;
    ViewportViewModel viewport_;
    GridViewModel grid_;
    PointerViewModel pointer_;
    SceneDrawingViewModel drawing_;
    OverlayViewModel overlay_;
    SimulationControlsViewModel simulation_;
    PresetsViewModel presets_;
    SettingsViewModel settings_;
    ElementListsViewModel lists_;
    InspectorViewModel inspector_;

public:
    explicit AppViewModel(
        SimulationSession& session,
        SimulationSettings& settings,
        SceneEditing& editing,
        DragService& drag,
        Camera& camera,
        const std::vector<SimulationPreset>& presets,
        const EditorParams& new_point_params
    )
        : session_(session)
        , drag_(drag)
        , selection_(session)
        , tools_(session, new_point_params)
        , viewport_(camera)
        , grid_(viewport_)
        , pointer_(session, editing, drag, viewport_, selection_, tools_)
        , drawing_(session, drag, selection_, tools_, pointer_)
        , overlay_(session, settings, tools_, pointer_)
        , simulation_(session, settings)
        , presets_(session, viewport_, presets)
        , settings_(settings)
        , lists_(session, selection_)
        , inspector_(session, editing, selection_, tools_) {}

    GET ToolsViewModel& tools() noexcept { return tools_; }
    GET SimulationControlsViewModel& simulation() noexcept { return simulation_; }
    GET PresetsViewModel& presets() noexcept { return presets_; }
    GET SettingsViewModel& settings() noexcept { return settings_; }
    GET ElementListsViewModel& lists() noexcept { return lists_; }
    GET InspectorViewModel& inspector() noexcept { return inspector_; }
    GET ViewportViewModel& viewport() noexcept { return viewport_; }
    GET GridViewModel& grid() noexcept { return grid_; }
    GET PointerViewModel& pointer() noexcept { return pointer_; }
    GET SceneDrawingViewModel& drawing() noexcept { return drawing_; }
    GET OverlayViewModel& overlay() noexcept { return overlay_; }

    void update(const double frame_dt) {
        session_.update(frame_dt, drag_.pull());
    }

    void toggle_simulation() { simulation_.toggle(); }
    void delete_selection() { inspector_.delete_selected(); }
    void cancel() { pointer_.cancel(); }
    void set_tool(const Tool tool) { tools_.set_tool(tool); }
    void reset_view() { viewport_.reset(); }
    void move_view(const Vec2 world_direction, const double pixels) { viewport_.move(world_direction, pixels); }
};
