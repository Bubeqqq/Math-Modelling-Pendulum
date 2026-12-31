module;

#include <imgui.h>

export module gui.pages.controls_info;

import gui.common.palette;

struct Shortcut final {
    const char* keys;
    const char* action;
};

constexpr Shortcut SHORTCUTS[] = {
    {"V / P / L / X", "Select, Point, Rod, Delete tool"},
    {"LMB", "Use the active tool"},
    {"RMB / Esc", "Cancel rod or selection"},
    {"Del", "Delete selection"},
    {"Space", "Start / pause"},
    {"MMB drag, WASD, arrows", "Pan the view"},
    {"Wheel", "Zoom"},
    {"R", "Reset view"},
    {"F11", "Toggle full screen"},
};

constexpr const char* NOTES[] = {
    "Stopped and paused: rods adapt their length to moved points.",
    "Running: rods are rigid, a dragged point is pulled physically.",
    "Stop restores the scene from before Start.",
    "Units: meters, kilograms, seconds. The Y axis points up.",
};

static void render_shortcuts() {
    if (!ImGui::BeginTable("##Shortcuts", 2, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) return;

    for (const auto& [keys, action] : SHORTCUTS) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::TextUnformatted(keys);
        ImGui::TableSetColumnIndex(1);
        ImGui::PushStyleColor(ImGuiCol_Text, palette::MUTED_TEXT);
        ImGui::TextUnformatted(action);
        ImGui::PopStyleColor();
    }

    ImGui::EndTable();
}

static void render_notes() {
    ImGui::PushStyleColor(ImGuiCol_Text, palette::MUTED_TEXT);
    for (const char* note : NOTES) {
        ImGui::BulletText("%s", note);
    }
    ImGui::PopStyleColor();
}

export namespace controls_info {

    void render() {
        render_shortcuts();
        ImGui::Spacing();
        render_notes();
    }

}
