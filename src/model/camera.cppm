module;

#include <algorithm>
#include <cmath>

#include "utils/macros.hpp"

export module model.camera;

import model.bounds;
import model.vec2;

export class Camera final {
    Vec2 offset_ = Vec2::zero();
    double scale_ = 1.0;

    static constexpr double ZOOM_STEP = 1.1;
    static constexpr double MIN_SCALE = 0.1;
    static constexpr double MAX_SCALE = 10.0;
    static constexpr double MAX_FIT_SCALE = 2.0;
    static constexpr double FIT_MARGIN = 60.0;

public:
    explicit Camera() = default;

    GET double scale() const noexcept {
        return scale_;
    }

    GET Vec2 to_screen(const Vec2 world) const noexcept {
        return world * scale_ + offset_;
    }

    GET Vec2 to_world(const Vec2 screen) const noexcept {
        return (screen - offset_) / scale_;
    }

    GET double to_screen_length(const double world_length) const noexcept {
        return world_length * scale_;
    }

    GET double to_world_length(const double screen_length) const noexcept {
        return screen_length / scale_;
    }

    void pan(const Vec2 screen_delta) {
        offset_ += screen_delta;
    }

    void zoom_at(const Vec2 screen_anchor, const double steps) {
        const Vec2 world_anchor = to_world(screen_anchor);
        scale_ = std::clamp(scale_ * std::pow(ZOOM_STEP, steps), MIN_SCALE, MAX_SCALE);
        offset_ = screen_anchor - world_anchor * scale_;
    }

    void reset() {
        offset_ = Vec2::zero();
        scale_ = 1.0;
    }

    void fit(const Bounds& bounds, const Vec2 viewport) {
        const Vec2 size = bounds.size();
        const Vec2 room = viewport - 2.0 * FIT_MARGIN * Vec2::one();

        const double scale_x = size.x > 0.0 ? room.x / size.x : MAX_FIT_SCALE;
        const double scale_y = size.y > 0.0 ? room.y / size.y : MAX_FIT_SCALE;

        scale_ = std::clamp(std::min({scale_x, scale_y, MAX_FIT_SCALE}), MIN_SCALE, MAX_SCALE);
        offset_ = viewport / 2.0 - bounds.center() * scale_;
    }
};
