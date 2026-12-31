module;

#include <imgui.h>

export module gui.panels.parameters_panel;

import gui.common.widgets;
import model.dynamics.simulation_params;
import utils.pin;
import viewmodel.panels.settings;

constexpr widgets::Range<double> DAMPING_RANGE{0.0, 2.0};
constexpr widgets::Range<double> GRAVITY_RANGE{-30.0, 30.0};

export class ParametersPanel final : public PinObject {
    SettingsViewModel& settings_;

public:
    explicit ParametersPanel(SettingsViewModel& settings)
        : settings_(settings) {}

    void render() {
        widgets::section("PARAMETERS");

        SimulationParams params = settings_.physics();
        bool changed = false;

        changed |= widgets::slider(
            "Air resistance [1/s]",
            "How quickly moving points lose speed. 0 means no energy loss.",
            params.damping, DAMPING_RANGE, "%.3f"
        );
        changed |= widgets::slider(
            "Gravity [m/s^2]",
            "Downward acceleration of every movable point, the same for all masses. Negative values pull up.",
            params.gravity, GRAVITY_RANGE, "%.2f"
        );

        if (changed) {
            settings_.set_physics(params);
        }

        ImGui::Spacing();
        if (ImGui::Button("Reset parameters", ImVec2(-1.0f, 0.0f))) {
            settings_.restore_default_physics();
        }
    }
};
