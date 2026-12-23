module;

#include "utils/macros.hpp"

export module model.line;

import model.vec2;
import model.point;
import utils.ints;
import utils.vector_map;

static double calculate_length(const Point& p1, const Point& p2) {
    return (p1.position() - p2.position()).length();
}

export class Line final {
    CONST_PROPERTY(usize, p1_idx)
    CONST_PROPERTY(usize, p2_idx)
    CONST_PROPERTY(double, target_length)
    CONST_PROPERTY(double, bounciness)

public:
    explicit Line(
        const usize p1_idx,
        const usize p2_idx,
        const double bounciness,
        const VectorMap<Point>& points
    )
        : p1_idx_(p1_idx)
        , p2_idx_(p2_idx)
        , target_length_(calculate_length(points[p1_idx], points[p2_idx]))
        , bounciness_(bounciness) {}

    GET bool contains(const usize p_idx) const {
        return p_idx == p1_idx_ || p_idx == p2_idx_;
    }
};
