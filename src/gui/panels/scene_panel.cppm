module;

#include <optional>

#include <imgui.h>

export module gui.panels.scene_panel;

import gui.common.dialog;
import gui.common.palette;
import gui.common.widgets;
import utils.ints;
import utils.pin;
import viewmodel.panels.presets;

constexpr const char* PRESET_DIALOG_ID = "Load preset";
constexpr const char* CLEAR_DIALOG_ID = "Clear scene?";
constexpr float PRESET_LIST_WIDTH = 420.0f;

export class ScenePanel final : public PinObject {
    PresetsViewModel& presets_;

public:
    explicit ScenePanel(PresetsViewModel& presets)
        : presets_(presets) {}

    void render() {
        widgets::section("PRESETS");

        const ImVec2 half(widgets::half_width(), 0.0f);
        if (ImGui::Button("Load preset", half)) {
            presets_.open_picker();
            dialog::open(PRESET_DIALOG_ID);
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear scene", half)) {
            dialog::open(CLEAR_DIALOG_ID);
        }

        render_preset_dialog();
        render_clear_dialog();
    }

private:
    void render_preset_dialog() {
        if (!dialog::begin(PRESET_DIALOG_ID)) return;

        ImGui::TextUnformatted("Choose a preset. The current scene will be replaced.");
        ImGui::Spacing();

        for (usize i = 0; i < presets_.count(); i++) {
            ImGui::PushID(static_cast<int>(i));
            const bool chosen = presets_.chosen() == i;
            if (ImGui::Selectable(presets_.name(i).c_str(), chosen, ImGuiSelectableFlags_NoAutoClosePopups, ImVec2(PRESET_LIST_WIDTH, 0.0f))) {
                presets_.choose(i);
            }
            ImGui::PopID();
        }

        ImGui::Spacing();
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + PRESET_LIST_WIDTH);
        if (const auto chosen = presets_.chosen()) {
            ImGui::TextDisabled("%s", presets_.description(chosen.value()).c_str());
        } else {
            ImGui::TextDisabled("No preset selected.");
        }
        ImGui::PopTextWrapPos();

        if (dialog::buttons("Load", palette::ACCENT, presets_.chosen().has_value()) == DialogChoice::Confirm) {
            presets_.load_chosen();
        }

        dialog::end();
    }

    void render_clear_dialog() {
        if (!dialog::begin(CLEAR_DIALOG_ID)) return;

        ImGui::TextUnformatted("All points and rods will be removed.");

        if (dialog::buttons("Clear", palette::RED) == DialogChoice::Confirm) {
            presets_.clear_scene();
        }

        dialog::end();
    }
};
