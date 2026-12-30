module;

#include <algorithm>
#include <chrono>
#include <cmath>
#include <optional>
#include <ranges>
#include <utility>

#include "utils/macros.hpp"

export module service.simulator;

import model.frame;
import model.line;
import model.point;
import model.structs;
import model.vec2;
import utils.epsilon;
import utils.ints;
import utils.pin;
import utils.vector_map;

constexpr usize CONSTRAINT_ITERATIONS = 4;
constexpr double MAX_SPEED = 960.0;
constexpr double DRAG_FACTOR = 0.3;
constexpr double DRAG_FACTOR_REFERENCE_TPS = 480.0;
constexpr double MAX_FRAME_TIME = 0.1;
constexpr double TICK_ROUNDING_TOLERANCE = 1.0e-6;

using Clock = std::chrono::steady_clock;
constexpr auto MAX_SIMULATION_TIME_PER_FRAME = std::chrono::milliseconds(12);

export class Simulator final : public PinObject {
    SimulationParams params_{};
    TimeParams time_params_{};
    double unsimulated_time_ = 0.0;

public:
    explicit Simulator(const SimulationParams& params, const TimeParams& time_params)
        : params_(params)
        , time_params_(time_params) {}

    GET const SimulationParams& params() const noexcept {
        return params_;
    }

    void set_params(const SimulationParams& params) {
        params_ = params;
    }

    GET const TimeParams& time_params() const noexcept {
        return time_params_;
    }

    void set_time_params(const TimeParams& time_params) {
        time_params_ = time_params;
    }

    void reset_clock() {
        unsimulated_time_ = 0.0;
    }

    void update(
        const double dt,
        Frame& frame,
        const std::optional<usize> drag_idx,
        const Vec2 mouse_pos
    ) {
        const double tick_dt = 1.0 / time_params_.ticks_per_second;
        unsimulated_time_ += std::min(dt, MAX_FRAME_TIME) * time_params_.speed;

        const auto due_ticks = static_cast<usize>(unsimulated_time_ / tick_dt + TICK_ROUNDING_TOLERANCE);
        const auto deadline = Clock::now() + MAX_SIMULATION_TIME_PER_FRAME;

        usize ticks = 0;
        while (ticks < due_ticks && Clock::now() < deadline) {
            run_tick(tick_dt, frame, drag_idx, mouse_pos);
            ticks++;
        }

        const bool fell_behind = ticks < due_ticks;
        unsimulated_time_ = fell_behind ? 0.0 : unsimulated_time_ - static_cast<double>(ticks) * tick_dt;
    }

private:
    void run_tick(
        const double dt,
        Frame& frame,
        const std::optional<usize> drag_idx,
        const Vec2 mouse_pos
    ) {
        const double max_shift = MAX_SPEED * dt;

        move_points(dt, frame, max_shift);

        if (drag_idx.has_value() && frame.contains_point(drag_idx.value())) {
            drag_towards_mouse(frame.points()[drag_idx.value()], mouse_pos, drag_factor(dt), max_shift);
        }

        for (usize i = 0; i < CONSTRAINT_ITERATIONS; i++) {
            restore_line_lengths(frame);
            resolve_point_collisions(frame);
            resolve_point_line_collisions(frame);
        }
    }

    // ---------- Motion ----------

    void move_points(const double dt, Frame& frame, const double max_shift) {
        const double air_resistance = std::exp(-params_.damping * dt);
        const Vec2 gravity_shift = params_.gravity * dt * dt * Vec2::down();

        for (Point& point : frame.points() | std::views::values) {
            move_point(point, air_resistance, gravity_shift, max_shift);
        }
    }

    static void move_point(
        Point& point,
        const double air_resistance,
        const Vec2 gravity_shift,
        const double max_shift
    ) {
        const Vec2 inertia_shift = (point.position() - point.previous_position()) * air_resistance;
        point.remember_position();

        if (point.inverse_mass() == 0) return;

        point.add_position(limit_movement(inertia_shift, max_shift) + gravity_shift);
    }

    static double drag_factor(const double dt) {
        return 1.0 - std::pow(1.0 - DRAG_FACTOR, dt * DRAG_FACTOR_REFERENCE_TPS);
    }

    static void drag_towards_mouse(Point& point, const Vec2 mouse_pos, const double factor, const double max_shift) {
        point.add_position(limit_movement(factor * (mouse_pos - point.position()), max_shift));
    }

    // ---------- Constraint: line length ----------

    static void restore_line_lengths(Frame& frame) {
        for (const Line& line : frame.lines() | std::views::values) {
            Point& p1 = frame.points()[line.p1_idx()];
            Point& p2 = frame.points()[line.p2_idx()];

            restore_line_length(p1, p2, line.target_length());
        }
    }

    static void restore_line_length(Point& p1, Point& p2, const double target_length) {
        const Vec2 p1_to_p2 = p2.position() - p1.position();
        const double distance = length(p1_to_p2);

        if (distance < EPSILON) return;

        change_distance(p1, p2, p1_to_p2 / distance, distance, target_length);
    }

    // ---------- Constraint: point vs point ----------

    void resolve_point_collisions(Frame& frame) {
        for (const usize p1_idx : frame.points() | std::views::keys) {
            for (const usize p2_idx : frame.points() | std::views::keys) {
                if (p1_idx >= p2_idx) continue;

                resolve_point_collision(frame.points()[p1_idx], frame.points()[p2_idx]);
            }
        }
    }

    void resolve_point_collision(Point& p1, Point& p2) {
        const double min_distance = 2 * params_.point_radius;
        const Vec2 p1_to_p2 = p2.position() - p1.position();
        const double distance = length(p1_to_p2);

        if (distance < min_distance) {
            // Coincident points have no direction between them, so pick an arbitrary one.
            const Vec2 direction = distance > EPSILON ? p1_to_p2 / distance : Vec2::right();
            change_distance(p1, p2, direction, distance, min_distance);
        }
    }

    // ---------- Constraint: point vs line ----------

    void resolve_point_line_collisions(Frame& frame) {
        for (Point& point : frame.points() | std::views::values) {
            for (const Line& line : frame.lines() | std::views::values) {
                Point& p1 = frame.points()[line.p1_idx()];
                Point& p2 = frame.points()[line.p2_idx()];

                const bool is_line_endpoint = &point == &p1 || &point == &p2;
                if (is_line_endpoint) continue;

                resolve_point_line_collision(point, p1, p2);
            }
        }
    }

    void resolve_point_line_collision(Point& point, Point& p1, Point& p2) {
        const Vec2 segment = p2.position() - p1.position();
        if (length_squared(segment) < EPSILON_SQ) return;

        const double t = closest_point_parameter(point.position(), p1.position(), segment);
        const Vec2 closest_point = p1.position() + t * segment;
        const Vec2 offset = point.position() - closest_point;

        const double min_distance = 0.5 * params_.line_width + params_.point_radius;

        if (length_squared(offset) < min_distance * min_distance) {
            const double penetration = min_distance - length(offset);
            push_point_and_line_apart(point, p1, p2, t, collision_normal(offset, segment), penetration);
        }
    }

    // Position of the segment point closest to `point`: 0 = segment start, 1 = segment end.
    static double closest_point_parameter(const Vec2 point, const Vec2 segment_start, const Vec2 segment) {
        const double t = (point - segment_start).dot(segment) / length_squared(segment);
        return std::clamp(t, 0.0, 1.0);
    }

    // Unit vector pointing from the line towards the point.
    static Vec2 collision_normal(const Vec2 offset, const Vec2 segment) {
        const double distance = length(offset);

        if (distance < EPSILON) {
            // The point lies on the line, so use the segment's perpendicular.
            const double segment_length = length(segment);
            return Vec2(-segment.y / segment_length, segment.x / segment_length);
        }

        return offset / distance;
    }

    // Splits the correction by inverse mass and, for the line's endpoints,
    // by how close the contact (t) is to each of them.
    static void push_point_and_line_apart(
        Point& point,
        Point& p1,
        Point& p2,
        const double t,
        const Vec2 normal,
        const double penetration
    ) {
        const double w = point.inverse_mass();
        const double w1 = p1.inverse_mass();
        const double w2 = p2.inverse_mass();

        const double p1_share = 1.0 - t;
        const double p2_share = t;

        const double weight_sum = w + p1_share * p1_share * w1 + p2_share * p2_share * w2;
        if (weight_sum <= EPSILON_SQ) return;

        const double lambda = penetration / weight_sum;

        point.add_position(w * lambda * normal);
        p1.subtract_position(p1_share * w1 * lambda * normal);
        p2.subtract_position(p2_share * w2 * lambda * normal);
    }

    // ---------- Shared helpers ----------

    // Moves both points along `direction` (unit vector from p1 to p2) so that their
    // distance becomes `target_distance`. The lighter point moves more.
    static void change_distance(
        Point& p1,
        Point& p2,
        const Vec2 direction,
        const double distance,
        const double target_distance
    ) {
        const double w1 = p1.inverse_mass();
        const double w2 = p2.inverse_mass();
        const double w_sum = w1 + w2;

        if (w_sum == 0.0) return;

        // Positive: pull together. Negative: push apart.
        const double error = distance - target_distance;

        p1.add_position(direction * error * w1 / w_sum);
        p2.subtract_position(direction * error * w2 / w_sum);
    }

    static Vec2 limit_movement(Vec2 shift, const double max_shift) {
        if (const double distance = length(shift); distance > max_shift) {
            shift *= max_shift / distance;
        }
        return shift;
    }

    static double length_squared(const Vec2 v) {
        return v.dot(v);
    }

    static double length(const Vec2 v) {
        return std::sqrt(length_squared(v));
    }
};
