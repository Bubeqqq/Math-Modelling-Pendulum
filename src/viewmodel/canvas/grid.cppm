module;

#include <cmath>
#include <format>
#include <string>
#include <vector>

#include "utils/macros.hpp"

export module viewmodel.canvas.grid;

import model.math.bounds;
import model.math.vec2;
import model.view.axis_grid;
import utils.pin;
import viewmodel.canvas.viewport;

export struct GridLine final {
    double screen;
    bool major;
};

export struct AxisTick final {
    double screen;
    std::string label;
};

// Vertical lines and x ticks hold screen x, horizontal lines and y ticks screen y.
export struct GridLayout final {
    std::vector<GridLine> vertical{};
    std::vector<GridLine> horizontal{};
    Vec2 origin{};
    std::vector<AxisTick> x_ticks{};
    std::vector<AxisTick> y_ticks{};
};

export class GridViewModel final : public PinObject {
    const ViewportViewModel& viewport_;

public:
    explicit GridViewModel(const ViewportViewModel& viewport)
        : viewport_(viewport) {}

    GET GridLayout layout(const double min_spacing_px) const {
        const GridSteps steps = axis_grid::steps(viewport_.to_world_length(min_spacing_px));
        const Bounds visible = viewport_.visible_area();
        const int decimals = steps.label_decimals();

        GridLayout layout;
        layout.origin = viewport_.to_screen(Vec2::zero());

        for (const double x : axis_grid::lines(visible.min().x, visible.max().x, steps.minor)) {
            layout.vertical.push_back({viewport_.to_screen(Vec2(x, 0.0)).x, steps.is_major(x)});
        }
        for (const double y : axis_grid::lines(visible.min().y, visible.max().y, steps.minor)) {
            layout.horizontal.push_back({viewport_.to_screen(Vec2(0.0, y)).y, steps.is_major(y)});
        }

        // The origin has a single "0" label of its own.
        for (const double x : axis_grid::lines(visible.min().x, visible.max().x, steps.major)) {
            if (std::abs(x) < steps.minor * 0.5) continue;
            layout.x_ticks.push_back({viewport_.to_screen(Vec2(x, 0.0)).x, std::format("{:.{}f}", x, decimals)});
        }
        for (const double y : axis_grid::lines(visible.min().y, visible.max().y, steps.major)) {
            if (std::abs(y) < steps.minor * 0.5) continue;
            layout.y_ticks.push_back({viewport_.to_screen(Vec2(0.0, y)).y, std::format("{:.{}f}", y, decimals)});
        }

        return layout;
    }
};
