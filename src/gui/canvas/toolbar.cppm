module;

#include <algorithm>

#include <imgui.h>

export module gui.canvas.toolbar;

import gui.common.palette;
import utils.pin;
import viewmodel.canvas.viewport;
import viewmodel.state.tools;

constexpr float GROUP_SPACING = 20.0f;

export class Toolbar final : public PinObject {
    ToolsViewModel& tools_;
    ViewportViewModel& viewport_;

public:
    explicit Toolbar(ToolsViewModel& tools, ViewportViewModel& viewport)
        : tools_(tools)
        , viewport_(viewport) {}

    void render(const float width) {
        const float start_x = ImGui::GetCursorPosX();

        tool_button("Select (V)", Tool::Select);
        ImGui::SameLine();
        tool_button("Point (P)", Tool::AddPoint);
        ImGui::SameLine();
        tool_button("Rod (L)", Tool::AddRod);
        ImGui::SameLine();
        tool_button("Delete (X)", Tool::Delete);

        constexpr const char* reset_label = "Reset view (R)";
        const float reset_width = ImGui::CalcTextSize(reset_label).x + 2.0f * ImGui::GetStyle().FramePadding.x;
        ImGui::SameLine(0.0f, GROUP_SPACING);
        ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), start_x + width - reset_width));
        if (ImGui::Button(reset_label)) {
            viewport_.reset();
        }
    }

private:
    void tool_button(const char* label, const Tool tool) {
        const bool active = tools_.tool() == tool;

        if (active) ImGui::PushStyleColor(ImGuiCol_Button, palette::ACCENT);
        if (ImGui::Button(label)) {
            tools_.set_tool(tool);
        }
        if (active) ImGui::PopStyleColor();
    }
};
