module;

#include <vector>

#include <imgui.h>

export module gui.simulation_panel;

import gui.palette;
import gui.widgets;
import model.structs;
import service.pendulum_vm;
import utils.ints;
import utils.pin;

constexpr double MIN_SPEED = 0.1;
constexpr double MAX_SPEED = 4.0;
constexpr u32 MIN_TPS = 60;
constexpr u32 MAX_TPS = 2000;
constexpr float STATE_BUTTON_HEIGHT = 34.0f;
constexpr const char* CLEAR_POPUP_ID = "Clear scene?";

export class SimulationPanel final : public PinObject {
    PendulumViewModel& view_model_;

    const std::vector<SimulationPreset>& presets_;
    const SimulationParams& sim_params_default_;
    const TimeParams& time_params_default_;

public:
    explicit SimulationPanel(
        PendulumViewModel& view_model,
        const std::vector<SimulationPreset>& presets,
        const SimulationParams& sim_params_default,
        const TimeParams& time_params_default
    )
        : view_model_(view_model)
        , presets_(presets)
        , sim_params_default_(sim_params_default)
        , time_params_default_(time_params_default) {}

    void render_controls() {
        widgets::section("SIMULATION");

        render_state_buttons();

        ImGui::Text("Status:");
        ImGui::SameLine();
        const SimulationState state = view_model_.state();
        ImGui::PushStyleColor(ImGuiCol_Text, palette::state_color(state));
        ImGui::TextUnformatted(palette::state_label(state));
        ImGui::PopStyleColor();

        if (ImGui::Button("Clear scene", ImVec2(-1.0f, 0.0f))) {
            ImGui::OpenPopup(CLEAR_POPUP_ID);
        }
        render_clear_confirmation();
    }

    void render_time() {
        widgets::section("TIME");

        TimeParams time_params = view_model_.time_params();
        constexpr ImGuiSliderFlags flags = ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp;
        bool changed = false;

        ImGui::TextUnformatted("Speed");
        ImGui::SetNextItemWidth(-1.0f);
        changed |= ImGui::SliderScalar(
            "##Speed", ImGuiDataType_Double, &time_params.speed, &MIN_SPEED, &MAX_SPEED, "%.2fx", flags
        );

        ImGui::TextUnformatted("Simulation TPS");
        ImGui::SetNextItemWidth(-1.0f);
        changed |= ImGui::SliderScalar(
            "##TPS", ImGuiDataType_U32, &time_params.ticks_per_second, &MIN_TPS, &MAX_TPS, "%u", flags
        );
        ImGui::SetItemTooltip("Physics ticks per second.\nHigher values are more accurate but cost more CPU.");

        if (changed) {
            view_model_.set_time_params(time_params);
        }
    }

    void render_params() {
        widgets::section("PARAMETERS");

        SimulationParams params = view_model_.params();
        bool changed = false;

        changed |= widgets::drag_double("Air resistance", params.damping, 0.01f, 0.0, 10.0, "%.3f");
        changed |= widgets::drag_double("Gravity", params.gravity, 5.0f, -3000.0, 3000.0, "%.1f");
        changed |= widgets::drag_double("Point radius", params.point_radius, 0.1f, 2.0, 40.0, "%.1f");
        changed |= widgets::drag_double("Rod width", params.line_width, 0.1f, 1.0, 15.0, "%.1f");

        if (changed) {
            view_model_.set_params(params);
        }

        ImGui::Spacing();
        if (ImGui::Button("Reset parameters", ImVec2(-1.0f, 0.0f))) {
            view_model_.set_params(sim_params_default_);
            view_model_.set_time_params(time_params_default_);
        }
    }

    void render_presets() {
        widgets::section("PRESETS");

        ImGui::SetNextItemWidth(-1.0f);
        if (ImGui::BeginCombo("##Presets", "Load preset...")) {
            for (const SimulationPreset& preset : presets_) {
                if (ImGui::Selectable(preset.name.c_str())) {
                    view_model_.load_preset(preset);
                }
            }
            ImGui::EndCombo();
        }
    }

private:
    void render_state_buttons() {
        const SimulationState state = view_model_.state();
        const ImVec2 size(widgets::half_width(), STATE_BUTTON_HEIGHT);

        if (state == SimulationState::Running) {
            if (widgets::colored_button("Pause", palette::AMBER, size)) {
                view_model_.pause();
            }
        } else {
            const char* label = state == SimulationState::Paused ? "Resume" : "Start";
            if (widgets::colored_button(label, palette::GREEN, size)) {
                view_model_.play();
            }
        }

        ImGui::SameLine();
        ImGui::BeginDisabled(state == SimulationState::Stopped);
        if (widgets::colored_button("Stop", palette::RED, size)) {
            view_model_.stop();
        }
        ImGui::EndDisabled();
    }

    void render_clear_confirmation() {
        if (!ImGui::BeginPopupModal(CLEAR_POPUP_ID, nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;

        ImGui::TextUnformatted("All points and rods will be removed.");
        ImGui::Spacing();

        if (widgets::colored_button("Clear", palette::RED, ImVec2(120.0f, 0.0f))) {
            view_model_.clear_scene();
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120.0f, 0.0f))) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
};
