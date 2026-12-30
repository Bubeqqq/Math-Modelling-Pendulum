module;

#include <optional>
#include <utility>

#include "utils/macros.hpp"

export module service.pendulum_vm;

import model.element;
import model.frame;
import model.point;
import model.structs;
import model.vec2;
import service.simulator;
import utils.history;
import utils.ints;
import utils.pin;

constexpr usize UNDO_CAPACITY = 100;

export enum class SimulationState {
    Stopped,
    Running,
    Paused,
};

#define $_POINT_SETTER_IMPL(type, name) \
    void set_point_##name(const usize idx, const type value) { \
        if (frame_.contains_point(idx)) { \
            frame_.points()[idx].set_##name(value); \
            on_point_edited(idx); \
        } \
    }

export class PendulumViewModel final : public PinObject {
    struct Drag final {
        usize point_idx;
        Vec2 grab_offset;
        bool moved = false;
    };

    Simulator& simulator_;

    Frame frame_{};
    Frame frame_before_start_{};
    History<Frame> history_{UNDO_CAPACITY};

    std::optional<Drag> drag_{};
    Vec2 mouse_pos_ = Vec2::zero();

    PROPERTY(SimulationState, state)

public:
    explicit PendulumViewModel(Simulator& simulator)
        : simulator_(simulator) {}

    GET const Frame& frame() const noexcept {
        return frame_;
    }

    GET const SimulationParams& params() const noexcept {
        return simulator_.params();
    }

    void set_params(const SimulationParams& params) {
        simulator_.set_params(params);
    }

    GET const TimeParams& time_params() const noexcept {
        return simulator_.time_params();
    }

    void set_time_params(const TimeParams& time_params) {
        simulator_.set_time_params(time_params);
    }

    GET Vec2 mouse_pos() const noexcept {
        return mouse_pos_;
    }

    GET std::optional<usize> physical_drag_idx() const {
        if (state_ != SimulationState::Running || !drag_.has_value()) {
            return std::nullopt;
        }
        return drag_->point_idx;
    }

    // ---------- Simulation state ----------

    void play() {
        if (state_ == SimulationState::Running) return;

        if (state_ == SimulationState::Stopped) {
            frame_before_start_ = frame_;
            simulator_.reset_clock();
        }
        change_state(SimulationState::Running);
    }

    void pause() {
        if (state_ == SimulationState::Running) {
            change_state(SimulationState::Paused);
        }
    }

    void toggle_play() {
        if (state_ == SimulationState::Running) {
            pause();
        } else {
            play();
        }
    }

    void stop() {
        if (state_ == SimulationState::Stopped) return;

        frame_ = frame_before_start_;
        change_state(SimulationState::Stopped);
    }

    void update(const double dt) {
        if (state_ == SimulationState::Running) {
            simulator_.update(dt, frame_, physical_drag_idx(), mouse_pos_);
        }
    }

    // ---------- History ----------

    GET bool can_undo() const {
        return state_ == SimulationState::Stopped && history_.can_undo();
    }

    GET bool can_redo() const {
        return state_ == SimulationState::Stopped && history_.can_redo();
    }

    void save_undo_point() {
        if (state_ == SimulationState::Stopped) {
            history_.push(frame_);
        }
    }

    void undo() {
        if (state_ != SimulationState::Stopped) return;

        if (auto previous = history_.undo(frame_)) {
            frame_ = std::move(previous.value());
        }
    }

    void redo() {
        if (state_ != SimulationState::Stopped) return;

        if (auto next = history_.redo(frame_)) {
            frame_ = std::move(next.value());
        }
    }

    // ---------- Scene ----------

    void clear_scene() {
        stop();
        if (frame_.empty()) return;

        save_undo_point();
        frame_ = Frame();
    }

    void load_preset(const SimulationPreset& preset) {
        stop();
        save_undo_point();
        frame_ = preset.frame;
        simulator_.set_params(preset.simulation_params);
    }

    usize add_point(
        const Vec2 position,
        const double mass,
        const bool fixed,
        const std::optional<usize> connect_to = std::nullopt
    ) {
        save_undo_point();
        const usize idx = frame_.add_point(position, mass, fixed);
        if (connect_to.has_value()) {
            frame_.add_line(connect_to.value(), idx);
        }
        return idx;
    }

    std::optional<usize> add_line(const usize p1_idx, const usize p2_idx) {
        if (!frame_.can_connect(p1_idx, p2_idx)) {
            return std::nullopt;
        }
        save_undo_point();
        return frame_.add_line(p1_idx, p2_idx);
    }

    bool remove(const ElementRef element) {
        if (!frame_.contains(element)) {
            return false;
        }
        save_undo_point();
        return frame_.remove(element);
    }

    $_POINT_SETTER_IMPL(Vec2, position)
    $_POINT_SETTER_IMPL(double, mass)
    $_POINT_SETTER_IMPL(bool, fixed)

    // ---------- Dragging ----------

    void begin_drag(const usize point_idx, const Vec2 mouse_pos) {
        if (!frame_.contains_point(point_idx)) return;

        drag_ = Drag {
            .point_idx = point_idx,
            .grab_offset = frame_.points()[point_idx].position() - mouse_pos,
        };
        mouse_pos_ = mouse_pos;
    }

    void drag_to(const Vec2 mouse_pos) {
        const bool mouse_moved = mouse_pos != mouse_pos_;
        mouse_pos_ = mouse_pos;

        if (!drag_.has_value() || !mouse_moved || state_ == SimulationState::Running) return;

        if (!drag_->moved) {
            save_undo_point();
            drag_->moved = true;
        }
        set_point_position(drag_->point_idx, mouse_pos + drag_->grab_offset);
    }

    void end_drag() {
        drag_.reset();
    }

private:
    void change_state(const SimulationState state) {
        state_ = state;
        drag_.reset();
    }

    void on_point_edited(const usize idx) {
        if (state_ != SimulationState::Running) {
            frame_.fit_lines_to_point(idx);
        }
    }
};
