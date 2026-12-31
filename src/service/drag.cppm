module;

#include <optional>

#include "utils/macros.hpp"

export module service.drag;

import model.dynamics.external_pull;
import model.math.vec2;
import service.scene_editing;
import service.session;
import utils.ints;
import utils.pin;

export class DragService final : public PinObject {
    struct Grab final {
        usize point_idx;
        Vec2 offset;
        usize scene_version;
    };

    SimulationSession& session_;
    SceneEditing& editing_;
    std::optional<Grab> grab_{};
    Vec2 cursor_ = Vec2::zero();

public:
    explicit DragService(SimulationSession& session, SceneEditing& editing)
        : session_(session)
        , editing_(editing) {}

    GET std::optional<usize> dragged_point() const {
        return is_valid() ? std::optional(grab_->point_idx) : std::nullopt;
    }

    GET std::optional<Pull> pull() const {
        if (!is_valid() || !session_.is_running()) return std::nullopt;
        return Pull{grab_->point_idx, target()};
    }

    void begin(const usize point_idx, const Vec2 cursor) {
        if (!session_.scene().contains_point(point_idx)) return;

        cursor_ = cursor;
        grab_ = Grab{point_idx, session_.scene().point(point_idx).position() - cursor, session_.scene_version()};
    }

    void move_to(const Vec2 cursor) {
        const bool moved = cursor != cursor_;
        cursor_ = cursor;

        if (moved && is_valid() && !session_.is_running()) {
            editing_.set_point_position(grab_->point_idx, target());
        }
    }

    void end() {
        grab_.reset();
    }

private:
    GET bool is_valid() const {
        return grab_.has_value()
            && grab_->scene_version == session_.scene_version()
            && session_.scene().contains_point(grab_->point_idx);
    }

    GET Vec2 target() const {
        return cursor_ + grab_->offset;
    }
};
