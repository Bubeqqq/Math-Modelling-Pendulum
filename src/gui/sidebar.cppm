module;

#include <vector>

#include <imgui.h>

export module gui.sidebar;

import gui.help_panel;
import gui.inspector_panel;
import gui.palette;
import gui.points_table;
import gui.simulation_panel;
import model.structs;
import service.editor;
import service.pendulum_vm;
import utils.pin;

constexpr float SIDEBAR_WIDTH = 300.0f;

export class Sidebar final : public PinObject {
    SimulationPanel simulation_panel_;
    InspectorPanel inspector_panel_;
    PointsTable points_table_;

public:
    explicit Sidebar(
        PendulumViewModel& view_model,
        Editor& editor,
        const std::vector<SimulationPreset>& presets,
        const SimulationParams& sim_params_default,
        const TimeParams& time_params_default
    )
        : simulation_panel_(view_model, presets, sim_params_default, time_params_default)
        , inspector_panel_(view_model, editor)
        , points_table_(view_model, editor) {}

    void render() {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, palette::SIDEBAR_BACKGROUND);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);

        if (ImGui::BeginChild("##Sidebar", ImVec2(SIDEBAR_WIDTH, 0.0f), ImGuiChildFlags_Borders)) {
            simulation_panel_.render_controls();
            simulation_panel_.render_time();
            inspector_panel_.render_selection();
            inspector_panel_.render_new_point();
            simulation_panel_.render_params();
            simulation_panel_.render_presets();
            points_table_.render();
            help_panel::render();
        }
        ImGui::EndChild();

        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }
};
