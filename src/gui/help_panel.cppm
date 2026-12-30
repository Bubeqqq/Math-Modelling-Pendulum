module;

#include <imgui.h>

export module gui.help_panel;

import gui.palette;
import gui.widgets;

struct Shortcut final {
    const char* keys;
    const char* action;
};

constexpr Shortcut SHORTCUTS[] = {
    {"V / P / L / X", "Select, Point, Rod, Delete tool"},
    {"LMB", "Use the active tool"},
    {"RMB / Esc", "Cancel rod or selection"},
    {"Del", "Delete selection"},
    {"Ctrl+Z / Ctrl+Y", "Undo / redo (stopped only)"},
    {"Space", "Start / pause"},
    {"MMB drag, WASD", "Pan the view"},
    {"Wheel", "Zoom"},
    {"F / R", "Fit view / reset view"},
};

export namespace help_panel {

    void render() {
        widgets::section("CONTROLS");

        if (!ImGui::BeginTable("##Shortcuts", 2, ImGuiTableFlags_SizingFixedFit)) return;

        ImGui::PushStyleColor(ImGuiCol_Text, palette::MUTED_TEXT);
        for (const auto& [keys, action] : SHORTCUTS) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(keys);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(action);
        }
        ImGui::PopStyleColor();

        ImGui::EndTable();
    }

}
