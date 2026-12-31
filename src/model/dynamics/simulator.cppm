module;

#include <algorithm>
#include <cmath>
#include <optional>
#include <ranges>
#include <vector>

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


struct Body final {
    usize idx;
    Point& point;
    double w;
};

static Body body(Scene& scene, const usize p_idx) {
    Point& point = scene.point(p_idx);
    return {p_idx, point, point.inverse_mass()};
}

static std::vector<Body> bodies(Scene& scene) {
    std::vector<Body> result;
    for (auto& [p_idx, point] : scene.mutable_points()) {
        result.push_back({p_idx, point, point.inverse_mass()});
    }
    return result;
}

struct RodEnds final {
    const Rod& rod;
    Body p1;
    Body p2;
};

static std::vector<RodEnds> rod_ends(Scene& scene) {
    std::vector<RodEnds> result;
    for (const Rod& rod : scene.rods() | std::views::values) {
        result.push_back({rod, body(scene, rod.p1_idx()), body(scene, rod.p2_idx())});
    }
    return result;
}


static void change_distance(
    const Body& p1,
    const Body& p2,
    const Vec2 direction,
    const double distance,
    const double target_distance
) {
    const double w_sum = p1.w + p2.w;

    if (w_sum == 0.0) return;

    // Positive: pull together. Negative: push apart.
    const double error = distance - target_distance;

    p1.point.add_position(direction * error * p1.w / w_sum);
    p2.point.subtract_position(direction * error * p2.w / w_sum);
}


static void restore_rod_length(const Body& p1, const Body& p2, const double target_length) {
    const Vec2 p1_to_p2 = p2.point.position() - p1.point.position();
    const double distance = p1_to_p2.length();

    if (distance < EPSILON) return;

    change_distance(p1, p2, p1_to_p2 / distance, distance, target_length);
}

static void restore_rod_lengths(const std::vector<RodEnds>& rods) {
    for (const RodEnds& ends : rods) {
        restore_rod_length(ends.p1, ends.p2, ends.rod.target_length());
    }
}


static void resolve_point_collision(const Body& p1, const Body& p2) {
    if (p1.w + p2.w == 0.0) return;

    const double min_distance = 2.0 * Point::RADIUS;
    const Vec2 p1_to_p2 = p2.point.position() - p1.point.position();

    const double reach = min_distance + EPSILON;
    if (p1_to_p2.dot(p1_to_p2) >= reach * reach) return;

    const double distance = p1_to_p2.length();

    if (distance < min_distance) {
        const Vec2 direction = distance > EPSILON ? p1_to_p2 / distance : Vec2::right();
        change_distance(p1, p2, direction, distance, min_distance);
    }
}

static void resolve_point_collisions(const std::vector<Body>& bodies) {
    for (usize i = 0; i < bodies.size(); i++) {
        for (usize j = i + 1; j < bodies.size(); j++) {
            resolve_point_collision(bodies[i], bodies[j]);
        }
    }
}


static Vec2 collision_normal(const Vec2 offset, const Vec2 segment) {
    const double distance = offset.length();

    if (distance < EPSILON) {
        const double segment_length = segment.length();
        return Vec2(-segment.y / segment_length, segment.x / segment_length);
    }

    return offset / distance;
}


static void push_point_and_rod_apart(
    const Body& point,
    const Body& p1,
    const Body& p2,
    const double t,
    const Vec2 normal,
    const double penetration
) {
    const double p1_share = 1.0 - t;
    const double p2_share = t;

    const double weight_sum = point.w + p1_share * p1_share * p1.w + p2_share * p2_share * p2.w;
    if (weight_sum <= EPSILON_SQ) return;

    const double lambda = penetration / weight_sum;

    point.point.add_position(point.w * lambda * normal);
    p1.point.subtract_position(p1_share * p1.w * lambda * normal);
    p2.point.subtract_position(p2_share * p2.w * lambda * normal);
}

static bool outside_box(const Vec2 point, const Vec2 a, const Vec2 b, const double reach) {
    return point.x < std::min(a.x, b.x) - reach
        || point.x > std::max(a.x, b.x) + reach
        || point.y < std::min(a.y, b.y) - reach
        || point.y > std::max(a.y, b.y) + reach;
}

static void resolve_point_rod_collision(const Body& point, const Body& p1, const Body& p2) {
    if (point.w == 0.0 && p1.w == 0.0 && p2.w == 0.0) return;

    const double min_distance = 0.5 * Rod::WIDTH + Point::RADIUS;
    const Vec2 position = point.point.position();
    const Vec2 start = p1.point.position();
    const Vec2 end = p2.point.position();

    if (outside_box(position, start, end, min_distance + EPSILON)) return;

    const Vec2 segment = end - start;
    if (segment.dot(segment) < EPSILON_SQ) return;

    const double t = geometry::closest_point_parameter(position, start, end);
    const Vec2 closest_point = start + t * segment;
    const Vec2 offset = position - closest_point;

    if (offset.dot(offset) < min_distance * min_distance) {
        const double penetration = min_distance - offset.length();
        push_point_and_rod_apart(point, p1, p2, t, collision_normal(offset, segment), penetration);
    }
}

static void resolve_point_rod_collisions(const std::vector<Body>& bodies, const std::vector<RodEnds>& rods) {
    for (const Body& point : bodies) {
        for (const RodEnds& ends : rods) {
            if (ends.rod.contains(point.idx)) continue;

            resolve_point_rod_collision(point, ends.p1, ends.p2);
        }
    }
}

export namespace simulator {

    void tick(Scene& scene, const SimulationParams& params, const double dt, const std::optional<Pull>& pull) {
        external_pull::before_move(scene, pull, dt);
        move_points(scene, params, dt);
        external_pull::after_move(scene, pull, dt);

        const std::vector<Body> points = bodies(scene);
        const std::vector<RodEnds> rods = rod_ends(scene);
        for (usize i = 0; i < CONSTRAINT_ITERATIONS; i++) {
            restore_rod_lengths(rods);
            resolve_point_collisions(points);
            resolve_point_rod_collisions(points, rods);
        }
    }

}
