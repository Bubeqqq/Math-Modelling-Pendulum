module;

#include <algorithm>
#include <ranges>
#include <vector>

#include "utils/macros.hpp"

export module model.constraints.constraint_solver;

import model.collision.contact_distance;
import model.collision.contact_pairs;
import model.constraints.point_point_contact;
import model.constraints.point_rod_contact;
import model.constraints.rod_constraint;
import model.scene.rod;
import model.scene.scene;
import model.stepping.limits;
import model.stepping.step_start;
import utils.ints;

// Gauss–Seidel: every constraint is corrected in turn, and the passes repeat until the largest error
// is within the tolerance or the pass limit is reached.
export class ConstraintSolver final {
    const PhysicsLimits& limits_;
    std::vector<RodConstraint> rods_{};
    std::vector<PointPointContact> point_contacts_{};
    std::vector<PointRodContact> rod_contacts_{};

public:
    explicit ConstraintSolver(const PhysicsLimits& limits)
        : limits_(limits) {}

    void prepare(const Scene& scene, const StepStart& step_start, const ContactPairs& pairs) {
        rods_.clear();
        point_contacts_.clear();
        rod_contacts_.clear();

        for (const Rod& rod : scene.rods() | std::views::values) {
            rods_.emplace_back(step_start.of(rod.p1_idx()), step_start.of(rod.p2_idx()), rod.target_length(), limits_.shake_min_alignment_cos);
        }
        for (const auto& [p1, p2] : pairs.point_pairs()) {
            point_contacts_.emplace_back(*p1, *p2, contact_distance::point_point(), limits_.position_tolerance_ratio);
        }
        for (const auto& [point, rod_p1, rod_p2] : pairs.point_rod_pairs()) {
            rod_contacts_.emplace_back(*point, *rod_p1, *rod_p2, contact_distance::point_rod(), limits_.position_tolerance_ratio);
        }
    }

    GET bool is_converged(const double position_error) const {
        return position_error < limits_.position_tolerance_ratio;
    }

    // Returns the largest relative error found in the last pass.
    double solve_positions() {
        double worst_error = 0.0;
        for (u32 i = 0; i < limits_.max_solver_iterations; i++) {
            worst_error = 0.0;
            for (RodConstraint& rod : rods_) worst_error = std::max(worst_error, rod.correct_position());
            for (PointPointContact& contact : point_contacts_) worst_error = std::max(worst_error, contact.correct_position());
            for (PointRodContact& contact : rod_contacts_) worst_error = std::max(worst_error, contact.correct_position());

            if (is_converged(worst_error)) break;
        }
        return worst_error;
    }

    void solve_velocities() {
        for (u32 i = 0; i < limits_.max_solver_iterations; i++) {
            double worst_error = 0.0;
            for (RodConstraint& rod : rods_) worst_error = std::max(worst_error, rod.correct_velocity());
            for (PointPointContact& contact : point_contacts_) worst_error = std::max(worst_error, contact.correct_velocity());
            for (PointRodContact& contact : rod_contacts_) worst_error = std::max(worst_error, contact.correct_velocity());

            if (worst_error < limits_.velocity_tolerance_mps) return;
        }
    }
};
