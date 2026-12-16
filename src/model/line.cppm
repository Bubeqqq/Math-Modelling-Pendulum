module;

#include <vector>
#include "utils/macros.hpp"

export module model.line;

import model.vec2;
import model.point;
import utils.ints;

export class Line final {
    usize p1_idx_;
    usize p2_idx_;
    CONST_PROPERTY(double, target_length)
    CONST_PROPERTY(double, bounciness)

public:
    explicit constexpr Line(const usize p1_idx, const usize p2_idx,
                            const std::vector<Point>& points,
                            const double bounciness = 0.0)
        : p1_idx_(p1_idx)
        , p2_idx_(p2_idx)
        , target_length_((points[p1_idx].position() - points[p2_idx].position()).length())
        , bounciness_(bounciness) {}

    bool contains(const usize point_idx) const {
        return p1_idx_ == point_idx || p2_idx_ == point_idx;
    }

    usize p1_idx() const { return p1_idx_; }
    usize p2_idx() const { return p2_idx_; }
};