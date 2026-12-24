module;

#include <cmath>
#include <ranges>
#include <utility>

#include "utils/macros.hpp"

export module service.simulator_impl;

import model.frame;
import model.line;
import model.point;
import model.vec2;
import service.simulator;
import utils.epsilon;
import utils.ints;
import utils.vector_map;

constexpr usize K_SUBSTEPS = 8;
constexpr double MAX_MOVEMENT = 2;
constexpr usize K_ITERATIONS = 4;

constexpr double D = 0.4;
constexpr double G = 981.0;
constexpr double POINT_RADIUS = 6;
constexpr double LINE_WIDTH = 1;

// TODO: This is a god object (Verlet integration, line constraints, collisions) - it needs to be divided
export class SimulatorImpl final : public Simulator {
    Frame frame_{};
    Frame last_frame_{};

public:
    explicit SimulatorImpl() = default;

    GET Frame& frame() override { return frame_; }

    void update(const double dt) override {
        const double sub_dt = dt / K_SUBSTEPS;

        for (usize j = 0; j < K_SUBSTEPS; j++) {
            Frame frame_copy = frame_;

            update_gravitation(sub_dt);

            for (usize i = 0; i < K_ITERATIONS; i++) {
                fix_lines();
                check_points_collision();
                check_point_line_collisions();
            }

            last_frame_ = std::move(frame_copy);
        }
    }

private:
    void update_gravitation(const double dt) {
        const double air_resistance = std::exp(-D * dt);

        for (const usize p_idx : frame_.points() | std::views::keys) {
            if (!last_frame_.contains_point(p_idx)) continue;

            Point& point = frame_.points()[p_idx];
            const Point& last_point = last_frame_.points()[p_idx];

            if (point.inverse_mass() == 0) continue;

            Vec2 d = (point.position() - last_point.position()) * air_resistance;
            if (const double L = std::sqrt(d.dot(d)); L > MAX_MOVEMENT) {
                d *= MAX_MOVEMENT / L;
            }

            point.add_position(d + G * dt * dt * Vec2::down());
        }
    }

    void fix_lines() {
        for (const Line& line : frame_.lines() | std::views::values) {
            Point& p1 = frame_.points()[line.p1_idx()];
            Point& p2 = frame_.points()[line.p2_idx()];

            const double w1 = p1.inverse_mass();
            const double w2 = p2.inverse_mass();
            const double w_sum = w1 + w2;

            if (w_sum == 0.0) continue;

            const Vec2 d = p2.position() - p1.position();
            const double L = std::sqrt(d.dot(d));

            if (L < EPSILON) continue;

            const Vec2 n = d / L;
            const double L0 = line.target_length();
            const double error = L - L0;

            p1.add_position(n * error * w1 / w_sum);
            p2.subtract_position(n * error * w2 / w_sum);
        }
    }

    void check_points_collision() {
        for (const usize p1_idx : frame_.points() | std::views::keys) {
            for (const usize p2_idx : frame_.points() | std::views::keys) {
                if (p1_idx >= p2_idx) continue;

                Point& p1 = frame_.points()[p1_idx];
                Point& p2 = frame_.points()[p2_idx];

                const double w1 = p1.inverse_mass();
                const double w2 = p2.inverse_mass();
                const double w_sum = w1 + w2;

                if (w_sum == 0.0) continue;

                const Vec2 d = p2.position() - p1.position();
                const double L = std::sqrt(d.dot(d));

                if (constexpr double R = 2 * POINT_RADIUS; L < R) {
                    const double change = R - L;

                    Vec2 n = Vec2::right();
                    if(L > EPSILON){
                        n = d / L;
                    }

                    p1.subtract_position(n * change * w1 / w_sum);
                    p2.add_position(n * change * w2 / w_sum);
                }
            }
        }
    }

    void check_point_line_collisions() {
        constexpr double R = 0.5 * LINE_WIDTH + POINT_RADIUS;
        constexpr double R_sq = R * R;

        for (Point& point: frame_.points() | std::views::values) {
            for (Line& line: frame_.lines() | std::views::values) {
                Point& p1 = frame_.points()[line.p1_idx()];
                Point& p2 = frame_.points()[line.p2_idx()];

                if (&point == &p1 || &point == &p2) continue;

                const double wp = point.inverse_mass();
                const double w1 = p1.inverse_mass();
                const double w2 = p2.inverse_mass();

                const Vec2 u = p2.position() - p1.position();
                const double u_len_sq = u.dot(u);

                if (u_len_sq < EPSILON_SQ) continue;

                const Vec2 v = point.position() - p1.position();
                double t = v.dot(u) / u_len_sq;

                if (t < 0.0) t = 0.0;
                if (t > 1.0) t = 1.0;

                const Vec2 q = p1.position() + t * u;
                const Vec2 d = point.position() - q;

                if (const double dist_sq = d.dot(d); dist_sq < R_sq) {
                    const double W = wp + (1.0 - t) * (1.0 - t) * w1 + t * t * w2;
                    if (W <= EPSILON_SQ) continue;

                    const double L = std::sqrt(dist_sq);
                    const double change = R - L;

                    Vec2 n;
                    if (L < EPSILON) {
                        const double lu = std::sqrt(u_len_sq);
                        n = Vec2(-u.y / lu, u.x / lu);
                    } else {
                        n = d / L;
                    }

                    const double lambda = change / W;

                    point.add_position(wp * lambda * n);
                    p1.subtract_position((1.0 - t) * w1 * lambda * n);
                    p2.subtract_position(t * w2 * lambda * n);
                }
            }
        }
    }
};
