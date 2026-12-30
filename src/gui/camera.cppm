module;

#include <imgui.h>
#include <algorithm>

#include "utils/macros.hpp"

export module gui.camera;

import utils.process;
import model.vec2;

// TODO: refactor required: logic to model

export class Camera{
    Vec2 offset = Vec2::zero();
    float screen_scale = 1.0f;

    static constexpr float ZOOM_FACTOR = 1.1f;
    static constexpr float MIN_SCALE = 0.1f;
    static constexpr float MAX_SCALE = 10.0f;

public:
    explicit Camera() = default;

    GET static ImVec2 to_screen(const ImVec2 origin, const Vec2 world) {
        return {
            origin.x + static_cast<float>(world.x),
            origin.y + static_cast<float>(world.y)
        };
    }

    GET Vec2 to_world(const ImVec2 origin, const ImVec2 screen) const {
        return Vec2(
            (static_cast<double>(screen.x - origin.x) - offset.x) / static_cast<double>(screen_scale),
            (static_cast<double>(screen.y - origin.y) - offset.y) / static_cast<double>(screen_scale)
        );
    }

    void translate_vertices(ImDrawList* draw_list, const int vtx_start, const ImVec2 canvas_p0) const {
        const auto off_x = static_cast<float>(offset.x);
        const auto off_y = static_cast<float>(offset.y);

        for (int i = vtx_start; i < draw_list->VtxBuffer.Size; i++) {
            ImVec2& pos = draw_list->VtxBuffer[i].pos;
            pos.x = canvas_p0.x + (pos.x - canvas_p0.x) * screen_scale + off_x;
            pos.y = canvas_p0.y + (pos.y - canvas_p0.y) * screen_scale + off_y;
        }
    }

    void zoom_into(const ImGuiIO& io, const ImVec2 canvas_p0){
        const float old_scale = screen_scale;
        const float factor = (io.MouseWheel > 0.0f) ? ZOOM_FACTOR : (1.0f / ZOOM_FACTOR);
        screen_scale = std::clamp(screen_scale * factor, MIN_SCALE, MAX_SCALE);

        const float mouse_x = io.MousePos.x - canvas_p0.x;
        const float mouse_y = io.MousePos.y - canvas_p0.y;
        const float scale_ratio = screen_scale / old_scale;

        offset.x = mouse_x - (mouse_x - offset.x) * scale_ratio;
        offset.y = mouse_y - (mouse_y - offset.y) * scale_ratio;
    }

    void move(const Vec2 move){
        offset += move;
    }
};
