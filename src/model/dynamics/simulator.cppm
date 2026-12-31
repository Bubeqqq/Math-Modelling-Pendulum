module;

#include <cmath>
#include <optional>
#include <ranges>

export module model.dynamics.simulator;

import model.dynamics.external_pull;
import model.dynamics.simulation_params;
import model.math.geometry;
import model.math.vec2;
import model.scene.point;
import model.scene.rod;
import model.scene.scene;
import utils.epsilon;
import utils.ints;

constexpr usize CONSTRAINT_ITERATIONS = 4;

// ---------- Motion ----------

static void move_point(Point& point, const double air_resistance, const Vec2 gravity_shift) {
    const Vec2 inertia_shift = point.last_shift() * air_resistance;
    point.remember_position();

    if (point.inverse_mass() == 0) return;

    point.add_position(inertia_shift + gravity_shift);
}

static void move_points(Scene& scene, const SimulationParams& params, const double dt) {
    const double air_resistance = std::exp(-params.damping * dt);
    const Vec2 gravity_shift = params.gravity * dt * dt * Vec2::down();

    for (Point& point : scene.mutable_points() | std::views::values) {
        move_point(point, air_resistance, gravity_shift);
    }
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

// ---------- Constraint: rod length ----------

static void restore_rod_length(Point& p1, Point& p2, const double target_length) {
    const Vec2 p1_to_p2 = p2.position() - p1.position();
    const double distance = p1_to_p2.length();

    if (distance < EPSILON) return;

    change_distance(p1, p2, p1_to_p2 / distance, distance, target_length);
}

static void restore_rod_lengths(Scene& scene) {
    for (const Rod& rod : scene.rods() | std::views::values) {
        restore_rod_length(scene.point(rod.p1_idx()), scene.point(rod.p2_idx()), rod.target_length());
    }
}

// ---------- Constraint: point vs point ----------

static void resolve_point_collision(Point& p1, Point& p2) {
    const double min_distance = 2.0 * Point::RADIUS;
    const Vec2 p1_to_p2 = p2.position() - p1.position();
    const double distance = p1_to_p2.length();

    if (distance < min_distance) {
        // Coincident points have no direction between them, so pick an arbitrary one.
        const Vec2 direction = distance > EPSILON ? p1_to_p2 / distance : Vec2::right();
        change_distance(p1, p2, direction, distance, min_distance);
    }
}

static void resolve_point_collisions(Scene& scene) {
    for (const usize p1_idx : scene.points() | std::views::keys) {
        for (const usize p2_idx : scene.points() | std::views::keys) {
            if (p1_idx >= p2_idx) continue;

            resolve_point_collision(scene.point(p1_idx), scene.point(p2_idx));
        }
    }
}

// ---------- Constraint: point vs rod ----------

// Unit vector pointing from the rod towards the point.
static Vec2 collision_normal(const Vec2 offset, const Vec2 segment) {
    const double distance = offset.length();

    if (distance < EPSILON) {
        // The point lies on the rod, so use the segment's perpendicular.
        const double segment_length = segment.length();
        return Vec2(-segment.y / segment_length, segment.x / segment_length);
    }

    return offset / distance;
}

// Splits the correction by inverse mass and, for the rod's endpoints,
// by how close the contact (t) is to each of them.
static void push_point_and_rod_apart(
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

static void resolve_point_rod_collision(Point& point, Point& p1, Point& p2) {
    const Vec2 segment = p2.position() - p1.position();
    if (segment.dot(segment) < EPSILON_SQ) return;

    const double t = geometry::closest_point_parameter(point.position(), p1.position(), p2.position());
    const Vec2 closest_point = p1.position() + t * segment;
    const Vec2 offset = point.position() - closest_point;

    const double min_distance = 0.5 * Rod::WIDTH + Point::RADIUS;

    if (offset.dot(offset) < min_distance * min_distance) {
        const double penetration = min_distance - offset.length();
        push_point_and_rod_apart(point, p1, p2, t, collision_normal(offset, segment), penetration);
    }
}

static void resolve_point_rod_collisions(Scene& scene) {
    for (const usize p_idx : scene.points() | std::views::keys) {
        for (const Rod& rod : scene.rods() | std::views::values) {
            if (rod.contains(p_idx)) continue;

            resolve_point_rod_collision(scene.point(p_idx), scene.point(rod.p1_idx()), scene.point(rod.p2_idx()));
        }
    }
}

export namespace simulator {

    void tick(Scene& scene, const SimulationParams& params, const double dt, const std::optional<Pull>& pull) {
        external_pull::before_move(scene, pull, dt);
        move_points(scene, params, dt);
        external_pull::after_move(scene, pull, dt);

        for (usize i = 0; i < CONSTRAINT_ITERATIONS; i++) {
            restore_rod_lengths(scene);
            resolve_point_collisions(scene);
            resolve_point_rod_collisions(scene);
        }
    }

}
