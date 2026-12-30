module;

#include <algorithm>
#include <cmath>
#include <optional>
#include <ranges>
#include <utility>

export module service.simulator_impl;

import model.frame;
import model.line;
import model.point;
import model.structs;
import model.vec2;
import service.simulator;
import utils.epsilon;
import utils.ints;
import utils.vector_map;

constexpr usize SUBSTEPS = 8;
constexpr usize CONSTRAINT_ITERATIONS = 4;
constexpr double MAX_MOVEMENT_PER_SUBSTEP = 2;
constexpr double DRAG_FACTOR = 0.3;

export class SimulatorImpl final : public Simulator {
    SimulationParams params_{};

public:
    explicit SimulatorImpl(const SimulationParams& sim_params_default)
        : params_(sim_params_default) {}

    void set_params(const SimulationParams& params) override {
        params_ = params;
    }

    void update(
        const double dt,
        Frame& frame,
        Frame& last_frame,
        const std::optional<usize> drag_idx,
        const Vec2 mouse_pos
    ) override {
        const double sub_dt = dt / SUBSTEPS;

        for (usize i = 0; i < SUBSTEPS; i++) {
            Frame frame_before_substep = frame;
            run_substep(sub_dt, frame, last_frame, drag_idx, mouse_pos);
            last_frame = std::move(frame_before_substep);
        }
    }

private:
    void run_substep(
        const double dt,
        Frame& frame,
        const Frame& last_frame,
        const std::optional<usize> drag_idx,
        const Vec2 mouse_pos
    ) {
        move_points(dt, frame, last_frame);

        if (drag_idx.has_value()) {
            drag_towards_mouse(frame.points()[drag_idx.value()], mouse_pos);
        }

        for (usize i = 0; i < CONSTRAINT_ITERATIONS; i++) {
            restore_line_lengths(frame);
            resolve_point_collisions(frame);
            resolve_point_line_collisions(frame);
        }
    }

    // ---------- Motion ----------

    void move_points(const double dt, Frame& frame, const Frame& last_frame) {
        const double air_resistance = std::exp(-params_.damping * dt);
        const Vec2 gravity_shift = params_.gravity * dt * dt * Vec2::down();

        for (const usize idx : frame.points() | std::views::keys) {
            if (!last_frame.contains_point(idx)) continue;

            move_point(frame.points()[idx], last_frame.points()[idx], air_resistance, gravity_shift);
        }
    }

    static void move_point(
        Point& point,
        const Point& last_point,
        const double air_resistance,
        const Vec2 gravity_shift
    ) {
        if (point.inverse_mass() == 0) return;

        const Vec2 inertia_shift = (point.position() - last_point.position()) * air_resistance;
        point.add_position(limit_movement(inertia_shift) + gravity_shift);
    }

    static void drag_towards_mouse(Point& point, const Vec2 mouse_pos) {
        point.add_position(limit_movement(DRAG_FACTOR * (mouse_pos - point.position())));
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

    static Vec2 limit_movement(Vec2 shift) {
        if (const double distance = length(shift); distance > MAX_MOVEMENT_PER_SUBSTEP) {
            shift *= MAX_MOVEMENT_PER_SUBSTEP / distance;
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
