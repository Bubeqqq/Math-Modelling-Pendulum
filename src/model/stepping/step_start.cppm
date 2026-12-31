module;

#include <algorithm>
#include <vector>

#include "utils/macros.hpp"

export module model.stepping.step_start;

import model.scene.point;
import model.scene.scene;
import model.stepping.memory_point;
import utils.ints;

export class StepStart final {
    std::vector<usize> ids_{};
    std::vector<MemoryPoint> points_{};

public:
    explicit StepStart() = default;

    void remember(Scene& scene) {
        ids_.clear();
        points_.clear();
        for (auto& [idx, point] : scene.mutable_points()) {
            ids_.push_back(idx);
            points_.emplace_back(point);
        }
    }

    GET const std::vector<usize>& ids() const noexcept {
        return ids_;
    }

    GET const std::vector<MemoryPoint>& points() const noexcept {
        return points_;
    }

    GET const MemoryPoint& of(const usize point_idx) const {
        const auto found = std::ranges::lower_bound(ids_, point_idx);
        return points_[static_cast<usize>(found - ids_.begin())];
    }

    GET double longest_travel() const {
        double longest = 0.0;
        for (const MemoryPoint& memory : points_) {
            longest = std::max(longest, (memory.point().position() - memory.last_position()).length());
        }
        return longest;
    }
};
