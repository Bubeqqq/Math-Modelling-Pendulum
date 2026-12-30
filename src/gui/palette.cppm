module;

#include <imgui.h>

export module gui.palette;

import service.pendulum_vm;

export namespace palette {

    constexpr ImVec4 GREEN(0.20f, 0.62f, 0.36f, 1.0f);
    constexpr ImVec4 AMBER(0.80f, 0.56f, 0.18f, 1.0f);
    constexpr ImVec4 RED(0.78f, 0.28f, 0.26f, 1.0f);
    constexpr ImVec4 ACCENT(0.26f, 0.46f, 0.78f, 1.0f);

    constexpr ImU32 SIDEBAR_BACKGROUND = IM_COL32(28, 30, 36, 255);
    constexpr ImU32 CANVAS_BACKGROUND = IM_COL32(18, 20, 25, 255);
    constexpr ImU32 GRID_MINOR = IM_COL32(255, 255, 255, 10);
    constexpr ImU32 GRID_MAJOR = IM_COL32(255, 255, 255, 24);
    constexpr ImU32 MUTED_TEXT = IM_COL32(175, 180, 192, 255);

    constexpr ImU32 LINE = IM_COL32(180, 195, 215, 230);
    constexpr ImU32 POINT_FIXED = IM_COL32(235, 95, 85, 255);
    constexpr ImU32 POINT_DYNAMIC = IM_COL32(80, 175, 255, 255);
    constexpr ImU32 POINT_BORDER = IM_COL32(240, 245, 255, 220);

    constexpr ImU32 HOVERED = IM_COL32(255, 255, 255, 150);
    constexpr ImU32 SELECTED = IM_COL32(255, 205, 80, 230);
    constexpr ImU32 DOOMED = IM_COL32(255, 70, 70, 255);
    constexpr ImU32 DRAGGED = IM_COL32(110, 220, 255, 220);
    constexpr ImU32 PENDING_LINE = IM_COL32(255, 205, 80, 150);

    constexpr ImVec4 FIXED_TEXT(0.92f, 0.37f, 0.33f, 1.0f);
    constexpr ImVec4 DYNAMIC_TEXT(0.31f, 0.69f, 1.0f, 1.0f);

    const char* state_label(const SimulationState state) {
        switch (state) {
            case SimulationState::Running: return "Running";
            case SimulationState::Paused: return "Paused";
            case SimulationState::Stopped: return "Stopped";
        }
        return "";
    }

    ImU32 state_color(const SimulationState state) {
        switch (state) {
            case SimulationState::Running: return IM_COL32(90, 215, 130, 220);
            case SimulationState::Paused: return IM_COL32(240, 185, 75, 220);
            case SimulationState::Stopped: return IM_COL32(175, 180, 192, 220);
        }
        return 0;
    }

}
