module;

#include <algorithm>
#include <functional>
#include <limits>
#include <ranges>
#include <vector>

export module model.stepping.step_scheduler;

import model.math.vec2;
import model.scene.point;
import model.scene.scene;
import model.stepping.limits;
import utils.ints;
import utils.pin;

struct PointState final {
    Vec2 position;
    Vec2 velocity;
};

// Runs the steps of one tick. A step that did not converge is redone as two halves while halving
// lowers the error, and whichever result has the lower error is kept. The halves count with the worse of the two.
export class StepScheduler final : public PinObject {
    using Step = std::function<double(double dt)>;
    using IsConverged = std::function<bool(double error)>;

    const PhysicsLimits& limits_;
    std::vector<std::vector<PointState>> start_states_;
    std::vector<std::vector<PointState>> result_states_;

public:
    explicit StepScheduler(const PhysicsLimits& limits)
        : limits_(limits)
        , start_states_(limits.max_step_halvings)
        , result_states_(limits.max_step_halvings) {}

    void run(Scene& scene, const double dt, const u32 substeps, const Step& step, const IsConverged& is_converged) {
        for (u32 i = 0; i < substeps; i++) {
            const double real_dt = dt / substeps;
            run_until_converged(scene, real_dt, step, is_converged, 0, std::numeric_limits<double>::infinity());
        }
    }

private:
    double run_until_converged(
        Scene& scene,
        const double dt,
        const Step& step,
        const IsConverged& is_converged,
        const u32 depth,
        const double parent_error
    ) {
        if (depth == limits_.max_step_halvings) {
            return step(dt);
        }

        capture(scene, start_states_[depth]);
        const double error = step(dt);
        if (is_converged(error) || error >= parent_error) return error;

        capture(scene, result_states_[depth]);
        restore(scene, start_states_[depth]);

        const double first_error = run_until_converged(scene, dt / 2.0, step, is_converged, depth + 1, error);
        const double second_error = run_until_converged(scene, dt / 2.0, step, is_converged, depth + 1, error);
        const double halves_error = std::max(first_error, second_error);
        if (halves_error < error) return halves_error;

        restore(scene, result_states_[depth]);
        return error;
    }

    static void capture(const Scene& scene, std::vector<PointState>& states) {
        states.clear();
        for (const Point& point : scene.points() | std::views::values) {
            states.push_back({
                .position = point.position(),
                .velocity = point.velocity()
            });
        }
    }

    static void restore(Scene& scene, const std::vector<PointState>& states) {
        usize i = 0;
        for (Point& point : scene.mutable_points() | std::views::values) {
            point.set_position(states[i].position);
            point.set_velocity(states[i].velocity);
            i++;
        }
    }
};
