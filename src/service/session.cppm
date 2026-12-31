module;

#include <optional>

#include "utils/macros.hpp"

export module service.session;

import model.dynamics.external_pull;
import model.scene.scene;
import model.scene.simulation_preset;
import model.simulation_state;
import model.stepping.limits;
import model.stepping.stepper;
import service.settings;
import service.simulation_clock;
import utils.ints;
import utils.pin;

export class SimulationSession final : public PinObject {
    SimulationSettings& settings_;
    Stepper stepper_;
    SimulationClock clock_{};

    Scene scene_{};
    Scene scene_before_start_{};

    PROPERTY(SimulationState, state)
    PROPERTY(usize, scene_version)
    PROPERTY(const SimulationPreset*, loaded_preset)

public:
    explicit SimulationSession(SimulationSettings& settings, const PhysicsLimits& limits)
        : settings_(settings)
        , stepper_(limits) {}

    GET const Scene& scene() const noexcept {
        return scene_;
    }

    GET Scene& editable_scene() noexcept {
        return scene_;
    }

    GET bool is_running() const noexcept {
        return state_ == SimulationState::Running;
    }

    GET double real_speed() const {
        return is_running() ? clock_.real_speed() : 0.0;
    }

    void start() {
        if (state_ == SimulationState::Running) return;

        if (state_ == SimulationState::Stopped) {
            scene_before_start_ = scene_;
            clock_.reset(settings_.time().speed);
        } else {
            clock_.restart_speed_measurement(settings_.time().speed);
        }
        state_ = SimulationState::Running;
    }

    void pause() {
        if (state_ == SimulationState::Running) {
            state_ = SimulationState::Paused;
        }
    }

    void toggle() {
        if (is_running()) {
            pause();
        } else {
            start();
        }
    }

    void stop() {
        if (state_ == SimulationState::Stopped) return;

        scene_.restore(scene_before_start_);
        state_ = SimulationState::Stopped;
    }

    void load_preset(const SimulationPreset& preset) {
        replace_scene(preset.scene);
        loaded_preset_ = &preset;
    }

    void clear_scene() {
        replace_scene(Scene());
        loaded_preset_ = nullptr;
    }

    void update(const double frame_dt, const std::optional<Pull>& pull) {
        if (!is_running()) return;

        clock_.advance(frame_dt, settings_.time(), [&](const double tick_dt) {
            stepper_.tick(scene_, settings_.physics(), tick_dt, pull);
        });
    }

private:
    void replace_scene(const Scene& scene) {
        stop();
        scene_ = scene;
        scene_version_++;
    }
};
