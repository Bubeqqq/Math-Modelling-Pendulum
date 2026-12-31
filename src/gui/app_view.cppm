module;

#include <imgui.h>

export module gui.app_view;

import gui.canvas.canvas;
import gui.common.dialog;
import gui.pages.info_page;
import gui.panels.inspector_panel;
import gui.panels.sidebar;
import model.math.vec2;
import utils.pin;
import viewmodel.app;
import viewmodel.state.tools;

constexpr float COLUMN_SPACING = 10.0f;
constexpr double KEYBOARD_PAN_SPEED = 700.0;

export class AppView final : public PinObject {
    AppViewModel& app_;

    Sidebar sidebar_;
    Canvas canvas_;
    InspectorPanel inspector_panel_;

public:
    explicit AppView(AppViewModel& app)
        : app_(app)
        , sidebar_(app.simulation(), app.presets(), app.settings(), app.lists())
        , canvas_(app.viewport(), app.pointer(), app.overlay(), app.grid(), app.drawing(), app.tools())
        , inspector_panel_(app.inspector()) {}

    void show(const double dt) {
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
            render_tabs(dt);
        }
        ImGui::End();

        ImGui::PopStyleVar(2);
    }

private:
    void render_tabs(const double dt) {
        if (!ImGui::BeginTabBar("##Pages")) return;

        if (ImGui::BeginTabItem("Simulator")) {
            handle_shortcuts(dt);
            render_simulator();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Info")) {
            info_page::render();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    void render_simulator() {
        sidebar_.render();

        ImGui::SameLine(0.0f, COLUMN_SPACING);
        const float canvas_width = ImGui::GetContentRegionAvail().x - InspectorPanel::WIDTH - COLUMN_SPACING;
        ImGui::BeginGroup();
        canvas_.render(canvas_width);
        ImGui::EndGroup();

        ImGui::SameLine(0.0f, COLUMN_SPACING);
        inspector_panel_.render();
    }

    void handle_shortcuts(const double dt) {
        if (ImGui::GetIO().WantTextInput || dialog::any_open()) return;

        app_.move_view(keyboard_pan_direction(), KEYBOARD_PAN_SPEED * dt);
        if (ImGui::IsKeyPressed(ImGuiKey_R, false)) app_.reset_view();

        if (ImGui::IsKeyPressed(ImGuiKey_Space, false)) app_.toggle_simulation();
        if (ImGui::IsKeyPressed(ImGuiKey_Delete, false)) app_.delete_selection();
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) app_.cancel();

        if (ImGui::IsKeyPressed(ImGuiKey_V, false)) app_.set_tool(Tool::Select);
        if (ImGui::IsKeyPressed(ImGuiKey_P, false)) app_.set_tool(Tool::AddPoint);
        if (ImGui::IsKeyPressed(ImGuiKey_L, false)) app_.set_tool(Tool::AddRod);
        if (ImGui::IsKeyPressed(ImGuiKey_X, false)) app_.set_tool(Tool::Delete);
    }

    static Vec2 keyboard_pan_direction() {
        Vec2 direction = Vec2::zero();
        if (ImGui::IsKeyDown(ImGuiKey_W) || ImGui::IsKeyDown(ImGuiKey_UpArrow)) direction += Vec2::up();
        if (ImGui::IsKeyDown(ImGuiKey_S) || ImGui::IsKeyDown(ImGuiKey_DownArrow)) direction += Vec2::down();
        if (ImGui::IsKeyDown(ImGuiKey_A) || ImGui::IsKeyDown(ImGuiKey_LeftArrow)) direction += Vec2::left();
        if (ImGui::IsKeyDown(ImGuiKey_D) || ImGui::IsKeyDown(ImGuiKey_RightArrow)) direction += Vec2::right();
        return direction;
    }
};
