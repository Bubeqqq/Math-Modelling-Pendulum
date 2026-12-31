module;

#include <algorithm>

export module model.math.geometry;

import model.math.vec2;
import utils.epsilon;

export namespace geometry {

    // 0 at the segment's start, 1 at its end.
    double closest_point_parameter(const Vec2 point, const Vec2 start, const Vec2 end) {
        const Vec2 segment = end - start;
        const double length_sq = segment.dot(segment);
        if (length_sq < EPSILON_SQ) return 0.0;

        return std::clamp((point - start).dot(segment) / length_sq, 0.0, 1.0);
    }

    double distance_to_segment(const Vec2 point, const Vec2 start, const Vec2 end) {
        const double t = closest_point_parameter(point, start, end);
        return (point - (start + t * (end - start))).length();
    }

}
