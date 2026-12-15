#pragma once

#include "model/frame.hpp"
#include "model/line.hpp"
#include "model/point.hpp"
#include "model/vec2.hpp"
#include "utils/int.hpp"
#include <utility>
#include <cmath>

namespace simulation {
    class Simulator final {
        private:
        model::Frame last_frame_;
        model::Frame current_frame_;
        bool have_last_frame_;

        const double max_movement_ = 2;
        const double alpha_ = 0.3;

        double d_ = 0.4;
        double g_ = 981.0;
        double point_radius_ = 6;
        double line_width_ = 1;

        void update_gravitation(const double delta_time){
            double air_resistance = exp(-d_ * delta_time);

            current_frame_.for_each_point(last_frame_,
                [this, delta_time, air_resistance](Point &p, const Point &p_prev){
                    if(p.inverse_mass() != 0){
                        const double x = p.position().x;
                        const double y = p.position().y;

                        const double x_prev = p_prev.position().x;
                        const double y_prev = p_prev.position().y;

                        double dx = (x - x_prev) * air_resistance;
                        double dy = (y - y_prev) * air_resistance;

                        const double L = sqrt(dx * dx + dy * dy);
                        
                        if(L > max_movement_){
                            dx = dx * max_movement_ / L;
                            dy = dy * max_movement_ / L;
                        }

                        p.add_position(Vec2(dx, dy + g_ * delta_time * delta_time));
                    }
            });
        }

        void fix_lines(){
            current_frame_.for_each_line([this](Line &l){
                Point &p1 = current_frame_.point(l.p1_idx());
                Point &p2 = current_frame_.point(l.p2_idx());
                
                const double x1 = p1.position().x;
                const double y1 = p1.position().y;

                const double x2 = p2.position().x;
                const double y2 = p2.position().y;

                const double w1 = p1.inverse_mass();
                const double w2 = p2.inverse_mass();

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
                p2.substract_position(Vec2(ub*error*nx, ub*error*ny));
            });
        }

        void move_to_mouse(const double grabbed_idx, const double mouse_x, const double mouse_y){
            if(grabbed_idx < 0)
                return;
            
            Point &p = current_frame_.point(grabbed_idx);

            const double x = p.position().x;
            const double y = p.position().y;

            double sx = alpha_ * (mouse_x - x);
            double sy = alpha_ * (mouse_y - y);

            const double L = sqrt(sx * sx + sy * sy);

            if(L > max_movement_){
                sx = sx * max_movement_ / L;
                sy = sy * max_movement_ / L;
            }

            p.add_position(Vec2(sx, sy));
        }

        void check_points_collision(){
            current_frame_.for_each_pair_of_points([this](Point& p1, Point& p2){
                const double x1 = p1.position().x;
                const double y1 = p1.position().y;

                const double x2 = p2.position().x;
                const double y2 = p2.position().y;

                const double w1 = p1.inverse_mass();
                const double w2 = p2.inverse_mass();

                if(w1 + w2 == 0.0)
                    return;

                const double dx = x2 - x1;
                const double dy = y2 - y1;

                const double L = sqrt(dx * dx + dy * dy);
                const double R = 2 * point_radius_;

                if(L < R){
                    const double change = R - L;
                    double nx = 1.0;
                    double ny = 0.0;
                    
                    if(L > 1e-6){
                        nx = dx / L;
                        ny = dy / L;
                    }

                    const double ua = w1 / (w1 + w2);
                    const double ub = w2 / (w1 + w2);

                    p1.substract_position(Vec2(ua * change * nx, ua * change * ny));
                    p2.add_position(Vec2(ub * change * nx, ub * change * ny));
                }

            });
        }

        void check_point_line_collisions() {
            const double R = 0.5 * line_width_ + point_radius_;
            const double R_sq = R * R;

            current_frame_.for_each_pair_of_point_and_line([this, R, R_sq](Point& p, Line& l) {
                Point& p1 = current_frame_.point(l.p1_idx());
                Point& p2 = current_frame_.point(l.p2_idx());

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
                else if (t > 1.0) t = 1.0;

                const double qx = p1.position().x + t * ux;
                const double qy = p1.position().y + t * uy;

                const double dx = p.position().x - qx;
                const double dy = p.position().y - qy;
                const double dist_sq = dx * dx + dy * dy;

                if (dist_sq < R_sq) {
                    const double W = wp + (1.0 - t) * (1.0 - t) * w1 + t * t * w2;
                    if (W <= 1e-12) return;

                    const double L = std::sqrt(dist_sq);
                    const double change = R - L;

                    double nx = 0.0;
                    double ny = 0.0;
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
                    p1.substract_position(Vec2((1.0 - t) * w1 * lambda * nx, (1.0 - t) * w1 * lambda * ny));
                    p2.substract_position(Vec2(t * w2 * lambda * nx, t * w2 * lambda * ny));
                }
            });
        }

        public:
        explicit Simulator(model::Frame frame)
            : current_frame_(std::move(frame)), have_last_frame_(false) {}

        void update_d(const double d_t){
            d_ = d_t;
        }

        void update_g(const double g){
            g_ = g;
        }

        void update_point_radius(const double point_radius){
            point_radius_ = point_radius;
        }

        void update_line_width(const double line_width){
            line_width_ = line_width;
        }

        model::Frame &step(const double delta_time, const double grabbed_idx, const double mouse_x, const double mouse_y) {
            if (!have_last_frame_) {
                have_last_frame_ = true;
                last_frame_ = current_frame_;
                return current_frame_;
            }

            constexpr usize kSubsteps = 8;
            constexpr usize kIterations = 4;
            const double sub_dt = delta_time / static_cast<double>(kSubsteps);

            for (usize j = 0; j < kSubsteps; j++) {
                model::Frame copy = current_frame_;

                update_gravitation(sub_dt);
                move_to_mouse(grabbed_idx, mouse_x, mouse_y);

                for (usize i = 0; i < kIterations; i++) {
                    fix_lines();
                    check_points_collision();
                    check_point_line_collisions();
                }

                last_frame_ = std::move(copy);
            }

            return current_frame_;
        }
    };
}