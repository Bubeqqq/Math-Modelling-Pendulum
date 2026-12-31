module;

#include <imgui.h>

export module gui.panels.time_panel;

import gui.common.widgets;
import model.dynamics.time_params;
import utils.pin;
import viewmodel.panels.settings;

constexpr widgets::Range<double> SPEED_RANGE{0.1, 4.0, true};

export class TimePanel final : public PinObject {
    SettingsViewModel& settings_;

public:
    explicit TimePanel(SettingsViewModel& settings)
        : settings_(settings) {}

    void render() {
        widgets::section("TIME");

        TimeParams time_params = settings_.time();
        const bool changed = widgets::slider(
            "Speed multiplier",
            "How fast simulated time runs compared to real time. If the computer cannot keep up, the simulation runs slower than set.",
            time_params.speed, SPEED_RANGE, "%.2f"
        );

        if (changed) {
            settings_.set_time(time_params);
        }

        ImGui::Spacing();
        if (ImGui::Button("Reset time settings", ImVec2(-1.0f, 0.0f))) {
            settings_.restore_default_time();
        }
    }
};
