module;

#include <algorithm>

#include "utils/macros.hpp"

export module model.scene.rod;

import model.math.vec2;
import model.scene.point;
import utils.epsilon;
import utils.ints;
import utils.vector_map;

export class Rod final {
    CONST_PROPERTY(usize, p1_idx)
    CONST_PROPERTY(usize, p2_idx)
    PROPERTY(double, target_length)

public:
    static constexpr double WIDTH = 0.03;
    // Two points closer than a diameter would collide, so a rod that holds them apart is never shorter.
    static constexpr double MIN_LENGTH = 2.0 * Point::RADIUS + EPSILON;

    explicit Rod(
        const usize p1_idx,
        const usize p2_idx,
        const VectorMap<Point>& points
    )
        : p1_idx_(p1_idx)
        , p2_idx_(p2_idx)
        , target_length_(calculate_length(points[p1_idx], points[p2_idx])) {}

    GET bool contains(const usize p_idx) const {
        return p_idx == p1_idx_ || p_idx == p2_idx_;
    }

    GET bool connects(const usize p1_idx, const usize p2_idx) const {
        return contains(p1_idx) && contains(p2_idx);
    }

    void fit_to(const VectorMap<Point>& points) {
        target_length_ = calculate_length(points[p1_idx_], points[p2_idx_]);
    }

private:
    static double calculate_length(const Point& p1, const Point& p2) {
        return std::max((p1.position() - p2.position()).length(), MIN_LENGTH);
    }
};
