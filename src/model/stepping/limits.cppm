export module model.stepping.limits;

import utils.ints;

export struct PhysicsLimits final {
    u32 max_solver_iterations;
    double position_tolerance_ratio;
    double velocity_tolerance_mps;
    double shake_min_alignment_cos;
    double max_step_travel_to_contact_ratio;
    u32 max_substeps;
    u32 max_step_halvings;
    double pull_rate_per_s;
};
