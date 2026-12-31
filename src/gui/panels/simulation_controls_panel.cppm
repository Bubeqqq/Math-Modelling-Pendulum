module;

#include <imgui.h>

export module gui.panels.simulation_controls_panel;

import gui.common.palette;
import gui.common.widgets;
import model.simulation_state;
import utils.pin;
import viewmodel.panels.simulation_controls;

constexpr float STATE_BUTTON_HEIGHT = 34.0f;

export class SimulationControlsPanel final : public PinObject {
    SimulationControlsViewModel& simulation_;

public:
    explicit SimulationControlsPanel(SimulationControlsViewModel& simulation)
        : simulation_(simulation) {}

    void render() {
        widgets::section("SIMULATION");

        render_state_buttons();

        ImGui::Text("Status:");
        ImGui::SameLine();
        const SimulationState state = simulation_.state();
        ImGui::PushStyleColor(ImGuiCol_Text, palette::state_color(state));
        ImGui::TextUnformatted(palette::state_label(state));
        ImGui::PopStyleColor();
    }

private:
    void render_state_buttons() {
        const SimulationState state = simulation_.state();
        const ImVec2 size(widgets::half_width(), STATE_BUTTON_HEIGHT);

        if (state == SimulationState::Running) {
            if (widgets::colored_button("Pause", palette::AMBER, size)) {
                simulation_.pause();
            }
        } else {
            const char* label = state == SimulationState::Paused ? "Resume" : "Start";
            if (widgets::colored_button(label, palette::GREEN, size)) {
                simulation_.start();
            }
        }

        ImGui::SameLine();
        ImGui::BeginDisabled(state == SimulationState::Stopped);
        if (widgets::colored_button("Stop", palette::RED, size)) {
            simulation_.stop();
        }
        ImGui::EndDisabled();
    }
};
