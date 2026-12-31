module;

#include <algorithm>
#include <optional>

export module model.view.picking;

import model.math.geometry;
import model.math.vec2;
import model.scene.element;
import model.scene.point;
import model.scene.rod;
import model.scene.scene;
import utils.ints;

export namespace picking {

    struct Tolerance final {
        double search_radius;
        double point_radius;
        double rod_half_width;
    };

    std::optional<usize> nearest_point(const Scene& scene, const Vec2 position, const Tolerance& tolerance) {
        std::optional<usize> best;
        double best_gap = tolerance.search_radius;

        for (const auto& [idx, point] : scene.points()) {
            const double gap = std::max(0.0, (point.position() - position).length() - tolerance.point_radius);
            if (gap <= best_gap) {
                best_gap = gap;
                best = idx;
            }
        }
        return best;
    }

    std::optional<usize> nearest_rod(const Scene& scene, const Vec2 position, const Tolerance& tolerance) {
        std::optional<usize> best;
        double best_gap = tolerance.search_radius;

        for (const auto& [idx, rod] : scene.rods()) {
            const double distance = geometry::distance_to_segment(
                position, scene.point(rod.p1_idx()).position(), scene.point(rod.p2_idx()).position()
            );
            const double gap = std::max(0.0, distance - tolerance.rod_half_width);
            if (gap <= best_gap) {
                best_gap = gap;
                best = idx;
            }
        }
        return best;
    }

    std::optional<ElementRef> nearest_element(const Scene& scene, const Vec2 position, const Tolerance& tolerance) {
        if (const auto point_idx = nearest_point(scene, position, tolerance)) {
            return ElementRef::point(point_idx.value());
        }
        if (const auto rod_idx = nearest_rod(scene, position, tolerance)) {
            return ElementRef::rod(rod_idx.value());
        }
        return std::nullopt;
    }

}
