module;

#include <algorithm>
#include <chrono>
#include <functional>

#include "utils/macros.hpp"

export module service.simulation_clock;

import model.dynamics.time_params;
import utils.ints;

using Clock = std::chrono::steady_clock;

constexpr double TICKS_PER_SECOND = 480.0;
constexpr double MAX_FRAME_TIME = 0.1;
constexpr double TICK_ROUNDING_TOLERANCE = 1.0e-6;
constexpr double SPEED_MEASUREMENT_WINDOW = 0.5;
constexpr auto MAX_SIMULATION_TIME_PER_FRAME = std::chrono::milliseconds(12);

// Turns the time of a rendered frame into a whole number of fixed physics ticks. When the ticks take
// longer than the frame budget, the rest of that frame's simulated time is dropped and the simulation slows down.
export class SimulationClock final {
    double unsimulated_time_ = 0.0;
    double measured_real_time_ = 0.0;
    double measured_simulated_time_ = 0.0;

    PROPERTY(double, real_speed)

public:
    explicit SimulationClock() = default;

    void reset(const double target_speed) {
        unsimulated_time_ = 0.0;
        restart_speed_measurement(target_speed);
    }

    void restart_speed_measurement(const double target_speed) {
        measured_real_time_ = 0.0;
        measured_simulated_time_ = 0.0;
        real_speed_ = target_speed;
    }

    void advance(const double frame_dt, const TimeParams& time, const std::function<void(double tick_dt)>& tick) {
        const double tick_dt = 1.0 / TICKS_PER_SECOND;
        unsimulated_time_ += std::min(frame_dt, MAX_FRAME_TIME) * time.speed;

        const auto due_ticks = static_cast<usize>(unsimulated_time_ / tick_dt + TICK_ROUNDING_TOLERANCE);
        const auto deadline = Clock::now() + MAX_SIMULATION_TIME_PER_FRAME;

        usize ticks = 0;
        while (ticks < due_ticks && Clock::now() < deadline) {
            tick(tick_dt);
            ticks++;
        }

        const bool fell_behind = ticks < due_ticks;
        unsimulated_time_ = fell_behind ? 0.0 : unsimulated_time_ - static_cast<double>(ticks) * tick_dt;
        measure_speed(frame_dt, static_cast<double>(ticks) * tick_dt);
    }

private:
    void measure_speed(const double real_time, const double simulated_time) {
        measured_real_time_ += real_time;
        measured_simulated_time_ += simulated_time;

        if (measured_real_time_ >= SPEED_MEASUREMENT_WINDOW) {
            real_speed_ = measured_simulated_time_ / measured_real_time_;
            measured_real_time_ = 0.0;
            measured_simulated_time_ = 0.0;
        }
    }
};
