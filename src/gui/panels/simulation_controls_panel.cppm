module;

#include <algorithm>
#include <format>
#include <string>

#include <imgui.h>

export module gui.panels.simulation_controls_panel;

import gui.common.palette;
import gui.common.widgets;
import model.dynamics.mechanics;
import model.math.vec2;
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

        render_mechanics();
    }

private:
    void render_mechanics() const {
        const MechanicalState mechanics = simulation_.mechanics();
        const Vec2 momentum = mechanics.momentum;

        if (!ImGui::BeginTable("##Mechanics", 2, ImGuiTableFlags_SizingStretchProp)) return;

        render_mechanics_row("Kinetic energy", std::format("{:.3f} J", mechanics.kinetic_energy));
        render_mechanics_row("Potential energy", std::format("{:.3f} J", mechanics.potential_energy));
        render_mechanics_row("Total energy", std::format("{:.3f} J", mechanics.total_energy()));
        render_mechanics_row("Momentum", std::format("{:.3f} kg*m/s", momentum.length()));

        ImGui::EndTable();
    }

    static void render_mechanics_row(const char* label, const std::string& value) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextDisabled("%s", label);
        ImGui::TableSetColumnIndex(1);
        const float right_aligned = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(value.c_str()).x;
        ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), right_aligned));
        ImGui::TextUnformatted(value.c_str());
    }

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
