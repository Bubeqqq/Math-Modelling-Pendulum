module;

#include <vector>

#include <imgui.h>

export module gui.app_view;

import gui.canvas;
import gui.sidebar;
import model.camera;
import model.structs;
import service.editor;
import service.pendulum_vm;
import utils.pin;

export class AppView final : public PinObject {
    PendulumViewModel& view_model_;
    Editor& editor_;

    Sidebar sidebar_;
    Canvas canvas_;

public:
    explicit AppView(
        PendulumViewModel& view_model,
        Editor& editor,
        Camera& camera,
        const std::vector<SimulationPreset>& presets,
        const SimulationParams& sim_params_default,
        const TimeParams& time_params_default
    )
        : view_model_(view_model)
        , editor_(editor)
        , sidebar_(view_model, editor, presets, sim_params_default, time_params_default)
        , canvas_(view_model, editor, camera) {}

    void show(const double dt) {
        handle_shortcuts();

        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        constexpr ImGuiWindowFlags root_flags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoScrollbar |
            ImGuiWindowFlags_NoScrollWithMouse;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 10.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

        if (ImGui::Begin("##PendulumAppRoot", nullptr, root_flags)) {
            sidebar_.render();
            ImGui::SameLine(0.0f, 10.0f);
            ImGui::BeginGroup();
            canvas_.render(dt);
            ImGui::EndGroup();
        }
        ImGui::End();

        ImGui::PopStyleVar(2);
    }

private:
    void handle_shortcuts() {
        const ImGuiIO& io = ImGui::GetIO();
        if (io.WantTextInput) return;

        if (io.KeyCtrl) {
            const bool redo = ImGui::IsKeyPressed(ImGuiKey_Y) || (io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_Z));
            if (redo) {
                view_model_.redo();
            } else if (ImGui::IsKeyPressed(ImGuiKey_Z)) {
                view_model_.undo();
            }
            return;
        }

        if (ImGui::IsKeyPressed(ImGuiKey_Space, false)) view_model_.toggle_play();
        if (ImGui::IsKeyPressed(ImGuiKey_Delete, false)) editor_.delete_selection();
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) editor_.cancel();

        if (ImGui::IsKeyPressed(ImGuiKey_V, false)) editor_.set_tool(Tool::Select);
        if (ImGui::IsKeyPressed(ImGuiKey_P, false)) editor_.set_tool(Tool::AddPoint);
        if (ImGui::IsKeyPressed(ImGuiKey_L, false)) editor_.set_tool(Tool::AddLine);
        if (ImGui::IsKeyPressed(ImGuiKey_X, false)) editor_.set_tool(Tool::Delete);
    }
};
