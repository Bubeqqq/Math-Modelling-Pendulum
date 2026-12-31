module;

#include <optional>

export module model.stepping.stepper;

import model.collision.contact_pairs;
import model.constraints.constraint_solver;
import model.dynamics.external_pull;
import model.dynamics.integrator;
import model.dynamics.simulation_params;
import model.scene.scene;
import model.stepping.limits;
import model.stepping.step_scheduler;
import model.stepping.step_start;
import model.stepping.substeps;
import utils.pin;

// SHAKE + RATTLE: positions are moved with velocities and projected back onto the constraints,
// then velocities are taken from the positions and stripped of the parts that break them.
export class Stepper final : public PinObject {
    const PhysicsLimits limits_;
    StepStart step_start_{};
    ContactPairs contact_pairs_{};
    ConstraintSolver solver_;
    StepScheduler scheduler_;

public:
    explicit Stepper(const PhysicsLimits& limits)
        : limits_(limits)
        , solver_(limits_)
        , scheduler_(limits_) {}

    void tick(Scene& scene, const SimulationParams& params, const double dt, const std::optional<Pull>& pull) {
        scheduler_.run(
            scene,
            dt,
            substeps::count(scene, params, pull, limits_, dt),
            [&](const double step_dt) { return step(scene, params, step_dt, pull); },
            [&](const double error) { return solver_.is_converged(error); }
        );
    }

private:
    double step(Scene& scene, const SimulationParams& params, const double dt, const std::optional<Pull>& pull) {
        step_start_.remember(scene);

        external_pull::before_move(scene, pull, limits_.pull_rate_per_s, dt);
        integrator::move_points(step_start_, params, dt);
        external_pull::after_move(scene, pull, limits_.pull_rate_per_s, dt);

        contact_pairs_.find(scene, step_start_);
        solver_.prepare(scene, step_start_, contact_pairs_);

        const double error = solver_.solve_positions();
        integrator::update_velocities(step_start_, params, dt, solver_.is_converged(error));
        solver_.solve_velocities();
        return error;
    }
};
