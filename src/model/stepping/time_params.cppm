export module model.stepping.time_params;

import utils.ints;

export struct TimeParams final {
    double speed;
    u32 ticks_per_second;
};
