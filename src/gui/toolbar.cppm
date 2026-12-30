module;

#include <imgui.h>

export module gui.toolbar;

import gui.palette;
import service.editor;
import service.pendulum_vm;
import utils.pin;

constexpr float GROUP_SPACING = 20.0f;

export struct ToolbarActions final {
    bool fit_view = false;
    bool reset_view = false;
};

export class Toolbar final : public PinObject {
    PendulumViewModel& view_model_;
    Editor& editor_;

public:
    explicit Toolbar(PendulumViewModel& view_model, Editor& editor)
        : view_model_(view_model)
        , editor_(editor) {}

    ToolbarActions render() {
        tool_button("Select (V)", Tool::Select);
        ImGui::SameLine();
        tool_button("Point (P)", Tool::AddPoint);
        ImGui::SameLine();
        tool_button("Rod (L)", Tool::AddLine);
        ImGui::SameLine();
        tool_button("Delete (X)", Tool::Delete);

        ImGui::SameLine(0.0f, GROUP_SPACING);
        render_history_buttons();

        ImGui::SameLine(0.0f, GROUP_SPACING);
        ToolbarActions actions;
        actions.fit_view = ImGui::Button("Fit view (F)");
        ImGui::SameLine();
        actions.reset_view = ImGui::Button("Reset view (R)");
        return actions;
    }

private:
    void tool_button(const char* label, const Tool tool) {
        const bool active = editor_.tool() == tool;

        if (active) ImGui::PushStyleColor(ImGuiCol_Button, palette::ACCENT);
        if (ImGui::Button(label)) {
            editor_.set_tool(tool);
        }
        if (active) ImGui::PopStyleColor();
    }

    void render_history_buttons() {
        ImGui::BeginDisabled(!view_model_.can_undo());
        if (ImGui::Button("Undo")) {
            view_model_.undo();
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(!view_model_.can_redo());
        if (ImGui::Button("Redo")) {
            view_model_.redo();
        }
        ImGui::EndDisabled();

        if (view_model_.state() != SimulationState::Stopped) {
            ImGui::SetItemTooltip("Undo and redo work only when the simulation is stopped.");
        }
    }
};
