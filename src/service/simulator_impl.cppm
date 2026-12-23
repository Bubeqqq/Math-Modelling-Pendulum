module;

#include <cmath>
#include <optional>
#include <utility>

#include "utils/macros.hpp"

export module service.simulator_impl;

import service.simulator;
import model.vec2;
import model.point;
import model.line;
import model.frame;
import utils.ints;
import utils.vector_map;

constexpr usize K_SUBSTEPS = 8;
constexpr double MAX_MOVEMENT = 2;
constexpr double ALPHA = 0.3;
constexpr usize K_ITERATIONS = 4;

constexpr double D = 0.4;
constexpr double G = 981.0;
constexpr double POINT_RADIUS = 6;
constexpr double LINE_WIDTH = 1;

export class SimulatorImpl final : public Simulator {
    Frame frame_{};
    Frame last_frame_{};

public:
    explicit SimulatorImpl() = default;

    GET const VectorMap<Point>& points() const override {
        return frame_.points();
    }
    GET const VectorMap<Line>& lines() const override {
        return frame_.lines();
    }

    usize add_point(const Vec2 position, const Vec2 velocity, const double inverse_mass) override {
        return frame_.add_point(position, velocity, inverse_mass);
    }
    bool remove_point(const usize idx) override {
        return frame_.remove_point(idx);
    }
    usize add_line(const usize p1_idx, const usize p2_idx, const double bounciness) override {
        return frame_.add_line(p1_idx, p2_idx, bounciness);
    }
    bool remove_line(const usize idx) override {
        return frame_.remove_line(idx);
    }

    // TODO: This is god object - it needs to be divided

    void update(const double dt, const std::optional<usize> grab_idx, const Vec2 mouse_pos) override {
        const double sub_dt = dt / K_SUBSTEPS;

        for (usize j = 0; j < K_SUBSTEPS; j++) {
            Frame frame_copy = frame_;

            update_gravitation(sub_dt);

            if (grab_idx.has_value()) {
                move_to_mouse(grab_idx.value(), mouse_pos);
            }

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
        double air_resistance = exp(-D * dt);

        frame_.for_each_point_update(last_frame_,
            [this, dt, air_resistance](auto, Point &p, const Point &p_last){
                if(p.inverse_mass() != 0){
                    const double x = p.position().x;
                    const double y = p.position().y;

                    const double x_prev = p_last.position().x;
                    const double y_prev = p_last.position().y;

                    double dx = (x - x_prev) * air_resistance;
                    double dy = (y - y_prev) * air_resistance;

                    if(const double L = sqrt(dx * dx + dy * dy); L > MAX_MOVEMENT){
                        dx = dx * MAX_MOVEMENT / L;
                        dy = dy * MAX_MOVEMENT / L;
                    }

                    p.add_position(Vec2(dx, dy + G * dt * dt));
                }
        });
    }

    void fix_lines() {
        frame_.for_each_line([this](auto, const Line &l){
            Point &p1 = frame_.points()[l.p1_idx()];
            Point &p2 = frame_.points()[l.p2_idx()];

            const double x1 = p1.position().x;
            const double y1 = p1.position().y;
            const double w1 = p1.inverse_mass();

            const double x2 = p2.position().x;
            const double y2 = p2.position().y;
            const double w2 = p2.inverse_mass();

            if (w1 + w2 == 0) return;

            const double dx = x2 - x1;
            const double dy = y2 - y1;

            const double L = sqrt(dx * dx + dy * dy);
            const double L0 = l.target_length();

            const double error = L - L0;

            const double nx = dx / L;
            const double ny = dy / L;

            const double ua = w1 / (w1 + w2);
            const double ub = w2 / (w1 + w2);

            p1.add_position(Vec2(ua*error*nx, ua*error*ny));
            p2.subtract_position(Vec2(ub*error*nx, ub*error*ny));
        });
    }

    void move_to_mouse(const usize grab_idx, const Vec2 mouse_pos){
        Point &p = frame_.points()[grab_idx];

        const double x = p.position().x;
        const double y = p.position().y;

        double sx = ALPHA * (mouse_pos.x - x);
        double sy = ALPHA * (mouse_pos.y - y);

        if (const double L = sqrt(sx * sx + sy * sy); L > MAX_MOVEMENT) {
            sx = sx * MAX_MOVEMENT / L;
            sy = sy * MAX_MOVEMENT / L;
        }

        p.add_position(Vec2(sx, sy));
    }

    void check_points_collision() {
        frame_.for_each_two_points([this](auto, Point& p1, auto, Point& p2){
            const double x1 = p1.position().x;
            const double y1 = p1.position().y;
            const double w1 = p1.inverse_mass();

            const double x2 = p2.position().x;
            const double y2 = p2.position().y;
            const double w2 = p2.inverse_mass();

            if (w1 + w2 == 0.0) return;

            const double dx = x2 - x1;
            const double dy = y2 - y1;

            const double L = sqrt(dx * dx + dy * dy);

            if (constexpr double R = 2 * POINT_RADIUS; L < R){
                const double change = R - L;
                double nx = 1.0;
                double ny = 0.0;

                if(L > 1e-6){
                    nx = dx / L;
                    ny = dy / L;
                }

                const double ua = w1 / (w1 + w2);
                const double ub = w2 / (w1 + w2);

                p1.subtract_position(Vec2(ua * change * nx, ua * change * ny));
                p2.add_position(Vec2(ub * change * nx, ub * change * ny));
            }

        });
    }

    void check_point_line_collisions() {
        constexpr double R = 0.5 * LINE_WIDTH + POINT_RADIUS;
        constexpr double R_sq = R * R;

        frame_.for_each_point_and_line([this, R, R_sq](auto, Point& p, auto, const Line& l) {
            Point& p1 = frame_.points()[l.p1_idx()];
            Point& p2 = frame_.points()[l.p2_idx()];

            if (&p == &p1 || &p == &p2) return;

            const double wp = p.inverse_mass();
            const double w1 = p1.inverse_mass();
            const double w2 = p2.inverse_mass();

            const double ux = p2.position().x - p1.position().x;
            const double uy = p2.position().y - p1.position().y;
            const double u_len_sq = ux * ux + uy * uy;

            if (u_len_sq < 1e-12) return;

            const double vx = p.position().x - p1.position().x;
            const double vy = p.position().y - p1.position().y;

            double t = (vx * ux + vy * uy) / u_len_sq;

            if (t < 0.0) t = 0.0;
            if (t > 1.0) t = 1.0;

            const double qx = p1.position().x + t * ux;
            const double qy = p1.position().y + t * uy;

            const double dx = p.position().x - qx;
            const double dy = p.position().y - qy;

            if (const double dist_sq = dx * dx + dy * dy; dist_sq < R_sq) {
                const double W = wp + (1.0 - t) * (1.0 - t) * w1 + t * t * w2;
                if (W <= 1e-12) return;

                const double L = std::sqrt(dist_sq);
                const double change = R - L;

                double nx, ny;
                if (L < 1e-6) {
                    const double L_u = std::sqrt(u_len_sq);
                    nx = -uy / L_u;
                    ny = ux / L_u;
                } else {
                    nx = dx / L;
                    ny = dy / L;
                }

                const double lambda = change / W;

                p.add_position(Vec2(wp * lambda * nx, wp * lambda * ny));
                p1.subtract_position(Vec2((1.0 - t) * w1 * lambda * nx, (1.0 - t) * w1 * lambda * ny));
                p2.subtract_position(Vec2(t * w2 * lambda * nx, t * w2 * lambda * ny));
            }
        });
    }
};
