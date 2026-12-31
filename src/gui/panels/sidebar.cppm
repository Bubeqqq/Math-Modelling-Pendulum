module;

#include <imgui.h>

export module gui.panels.sidebar;

import gui.common.palette;
import gui.common.widgets;
import gui.panels.parameters_panel;
import gui.panels.points_table;
import gui.panels.rods_table;
import gui.panels.scene_panel;
import gui.panels.simulation_controls_panel;
import gui.panels.time_panel;
import utils.pin;
import viewmodel.panels.element_lists;
import viewmodel.panels.presets;
import viewmodel.panels.settings;
import viewmodel.panels.simulation_controls;

export class Sidebar final : public PinObject {
    SimulationControlsPanel simulation_panel_;
    ScenePanel scene_panel_;
    TimePanel time_panel_;
    ParametersPanel parameters_panel_;
    PointsTable points_table_;
    RodsTable rods_table_;

public:
    static constexpr float WIDTH = 300.0f;

    explicit Sidebar(
        SimulationControlsViewModel& simulation,
        PresetsViewModel& presets,
        SettingsViewModel& settings,
        ElementListsViewModel& lists
    )
        : simulation_panel_(simulation)
        , scene_panel_(presets)
        , time_panel_(settings)
        , parameters_panel_(settings)
        , points_table_(lists)
        , rods_table_(lists) {}

    void render() {
        if (widgets::begin_side_panel("##Sidebar", WIDTH, palette::SIDEBAR_BACKGROUND)) {
            simulation_panel_.render();
            scene_panel_.render();
            time_panel_.render();
            parameters_panel_.render();
            points_table_.render();
            rods_table_.render();
        }
        widgets::end_side_panel();
    }
};
