module;

#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

#include "utils/macros.hpp"

export module model.view.axis_grid;

constexpr std::array STEP_MANTISSAS{1.0, 2.0, 5.0};

export struct GridSteps final {
    double minor;
    double major;

    GET bool is_major(const double coordinate) const {
        const long long minor_index = std::llround(coordinate / minor);
        return minor_index % std::llround(major / minor) == 0;
    }

    GET int label_decimals() const {
        return std::max(0, static_cast<int>(-std::floor(std::log10(major))));
    }
};

export namespace axis_grid {

    GridSteps steps(const double min_step) {
        const double magnitude = std::pow(10.0, std::floor(std::log10(min_step)));

        for (const double mantissa : STEP_MANTISSAS) {
            const double minor = mantissa * magnitude;
            if (minor >= min_step) {
                return {minor, minor * (mantissa == 5.0 ? 2.0 : 5.0)};
            }
        }
        const double minor = 10.0 * magnitude;
        return {minor, 5.0 * minor};
    }

    std::vector<double> lines(const double from, const double to, const double step) {
        std::vector<double> result;
        const auto first = static_cast<long long>(std::ceil(from / step));
        const auto last = static_cast<long long>(std::floor(to / step));
        for (long long i = first; i <= last; i++) {
            result.push_back(static_cast<double>(i) * step);
        }
        return result;
    }

}
