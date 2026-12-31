module;

#include <imgui.h>

export module lib.imvec;

import model.math.vec2;

export namespace imvec {

    ImVec2 from(const Vec2 v) {
        return {static_cast<float>(v.x), static_cast<float>(v.y)};
    }

    Vec2 to_vec2(const ImVec2 v) {
        return {v.x, v.y};
    }

    ImVec2 add(const ImVec2 a, const ImVec2 b) {
        return {a.x + b.x, a.y + b.y};
    }

    ImVec2 subtract(const ImVec2 a, const ImVec2 b) {
        return {a.x - b.x, a.y - b.y};
    }

}
