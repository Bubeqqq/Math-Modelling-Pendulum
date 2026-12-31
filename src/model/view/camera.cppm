module;

#include <algorithm>
#include <cmath>

#include "utils/macros.hpp"

export module model.view.camera;

import model.math.bounds;
import model.math.vec2;

export struct CameraSettings final {
    Bounds home_area;
    double zoom_step;
    double min_scale;
    double max_scale;
    double home_margin;
};

// Screen space: pixels, Y down, origin in the top-left corner of the viewport.
// World space: meters, Y up.
export class Camera final {
    const CameraSettings settings_;
    Vec2 offset_ = Vec2::zero();
    double scale_ = 1.0;
    Vec2 viewport_ = Vec2::zero();
    bool reset_pending_ = true;

public:
    explicit Camera(const CameraSettings& settings)
        : settings_(settings) {}

    GET Vec2 to_screen(const Vec2 world) const noexcept {
        return to_screen_direction(world) * scale_ + offset_;
    }

    GET Vec2 to_world(const Vec2 screen) const noexcept {
        return to_screen_direction(screen - offset_) / scale_;
    }

    GET double to_screen_length(const double world_length) const noexcept {
        return world_length * scale_;
    }

    GET double to_world_length(const double screen_length) const noexcept {
        return screen_length / scale_;
    }

    GET Bounds visible_area() const {
        Bounds area{to_world(Vec2::zero()), to_world(Vec2::zero())};
        area.include(to_world(viewport_));
        return area;
    }

    // The horizontal span of the world stays the same; the vertical one follows the aspect ratio.
    void set_viewport(const Vec2 viewport) {
        if (has_viewport() && viewport.x > 0.0) {
            const Vec2 center = to_world(viewport_ / 2.0);
            scale_ = clamp_scale(scale_ * viewport.x / viewport_.x);
            offset_ = viewport / 2.0 - to_screen_direction(center) * scale_;
        }
        viewport_ = viewport;

        if (reset_pending_) {
            reset();
        }
    }

    void pan(const Vec2 screen_delta) {
        offset_ += screen_delta;
    }

    void move_view(const Vec2 world_direction, const double pixels) {
        offset_ -= to_screen_direction(world_direction) * pixels;
    }

    void zoom_at(const Vec2 screen_anchor, const double steps) {
        const Vec2 world_anchor = to_world(screen_anchor);
        scale_ = clamp_scale(scale_ * std::pow(settings_.zoom_step, steps));
        offset_ = screen_anchor - to_screen_direction(world_anchor) * scale_;
    }

    void reset() {
        reset_pending_ = !has_viewport();
        if (reset_pending_) return;

        const Bounds& home = settings_.home_area;
        const double margin = settings_.home_margin;
        const double room_x = std::max(viewport_.x - 2.0 * margin, 1.0);
        const double room_y = std::max(viewport_.y - 2.0 * margin, 1.0);

        scale_ = clamp_scale(std::min(room_x / home.size().x, room_y / home.size().y));
        offset_ = viewport_ / 2.0 - to_screen_direction(home.center()) * scale_;
    }

private:
    GET double clamp_scale(const double scale) const noexcept {
        return std::clamp(scale, settings_.min_scale, settings_.max_scale);
    }

    static constexpr Vec2 to_screen_direction(const Vec2 v) noexcept {
        return {v.x, -v.y};
    }

    GET bool has_viewport() const noexcept {
        return viewport_.x > 0.0 && viewport_.y > 0.0;
    }
};
