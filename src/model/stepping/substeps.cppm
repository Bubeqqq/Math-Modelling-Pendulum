module;

#include <algorithm>
#include <cmath>
#include <optional>
#include <ranges>

export module model.stepping.substeps;

import model.collision.contact_distance;
import model.dynamics.external_pull;
import model.dynamics.simulation_params;
import model.scene.point;
import model.scene.scene;
import model.stepping.limits;
import utils.ints;

export namespace substeps {

    // Enough substeps that no point travels more than a fraction of a contact distance in one of them.
    u32 count(
        const Scene& scene,
        const SimulationParams& params,
        const std::optional<Pull>& pull,
        const PhysicsLimits& limits,
        const double dt
    ) {
        double fastest = 0.0;
        for (const Point& point : scene.points() | std::views::values) {
            if (point.inverse_mass() != 0) {
                fastest = std::max(fastest, point.velocity().length());
            }
        }
        fastest = std::max(fastest, external_pull::speed(scene, pull, limits.pull_rate_per_s));

        const double travel = fastest * dt + std::abs(params.gravity) * dt * dt;
        const double safe_travel = limits.max_step_travel_to_contact_ratio
            * std::min(contact_distance::point_point(), contact_distance::point_rod());

        return std::clamp(static_cast<u32>(std::ceil(travel / safe_travel)), 1u, limits.max_substeps);
    }

}
