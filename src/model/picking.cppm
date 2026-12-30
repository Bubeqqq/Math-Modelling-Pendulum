module;

#include <algorithm>
#include <optional>

export module model.picking;

import model.element;
import model.frame;
import model.line;
import model.point;
import model.vec2;
import utils.ints;

static double distance_to_segment(const Vec2 p, const Vec2 a, const Vec2 b) {
    const Vec2 ab = b - a;
    const double length_sq = ab.dot(ab);
    if (length_sq <= 1e-12) {
        return (p - a).length();
    }
    const double t = std::clamp((p - a).dot(ab) / length_sq, 0.0, 1.0);
    return (p - (a + t * ab)).length();
}

export namespace picking {

    struct Tolerance final {
        double search_radius;
        double point_radius;
        double line_half_width;
    };

    enum class Filter {
        Any,
        PointsOnly,
    };

    std::optional<ElementRef> nearest(
        const Frame& frame,
        const Vec2 position,
        const Tolerance& tolerance,
        const Filter filter
    ) {
        const double point_priority_bonus = 0.5 * tolerance.search_radius;

        std::optional<ElementRef> best;
        double best_score = tolerance.search_radius;

        for (const auto& [idx, point] : frame.points()) {
            const double gap = std::max(0.0, (point.position() - position).length() - tolerance.point_radius);
            const double score = gap - point_priority_bonus;
            if (gap <= tolerance.search_radius && score < best_score) {
                best_score = score;
                best = ElementRef::point(idx);
            }
        }

        if (filter == Filter::PointsOnly) {
            return best;
        }

        for (const auto& [idx, line] : frame.lines()) {
            const double distance = distance_to_segment(
                position,
                frame.points()[line.p1_idx()].position(),
                frame.points()[line.p2_idx()].position()
            );
            const double gap = std::max(0.0, distance - tolerance.line_half_width);
            if (gap <= tolerance.search_radius && gap < best_score) {
                best_score = gap;
                best = ElementRef::line(idx);
            }
        }

        return best;
    }

}
