module;

#include "utils/macros.hpp"

export module viewmodel.canvas.viewport;

import model.math.bounds;
import model.math.vec2;
import model.view.camera;
import utils.pin;

export class ViewportViewModel final : public PinObject {
    Camera& camera_;

public:
    explicit ViewportViewModel(Camera& camera)
        : camera_(camera) {}

    void set_size(const Vec2 size) { camera_.set_viewport(size); }
    void pan(const Vec2 screen_delta) { camera_.pan(screen_delta); }
    void zoom_at(const Vec2 screen_anchor, const double steps) { camera_.zoom_at(screen_anchor, steps); }
    void move(const Vec2 world_direction, const double pixels) { camera_.move_view(world_direction, pixels); }
    void reset() { camera_.reset(); }

    GET Vec2 to_screen(const Vec2 world) const { return camera_.to_screen(world); }
    GET Vec2 to_world(const Vec2 screen) const { return camera_.to_world(screen); }
    GET double to_screen_length(const double world_length) const { return camera_.to_screen_length(world_length); }
    GET double to_world_length(const double screen_length) const { return camera_.to_world_length(screen_length); }
    GET Bounds visible_area() const { return camera_.visible_area(); }
};
