module;

#include <imgui.h>

export module gui.pages.info_page;

import gui.common.palette;
import gui.common.widgets;
import gui.pages.controls_info;

constexpr float MAX_TEXT_WIDTH = 760.0f;
constexpr float PAGE_PADDING = 24.0f;

constexpr const char* MODEL_DESCRIPTION = "";

export namespace info_page {

    void render() {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, palette::SIDEBAR_BACKGROUND);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(PAGE_PADDING, PAGE_PADDING));

        if (ImGui::BeginChild("##InfoPage", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding)) {
            widgets::section("CONTROLS");
            controls_info::render();

            ImGui::Spacing();
            widgets::section("MATHEMATICAL MODEL");
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + MAX_TEXT_WIDTH);
            ImGui::TextUnformatted(MODEL_DESCRIPTION);
            ImGui::PopTextWrapPos();
        }
        ImGui::EndChild();

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();
    }

}
