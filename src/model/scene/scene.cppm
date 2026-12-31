module;

#include <algorithm>
#include <optional>
#include <ranges>
#include <vector>

#include "utils/macros.hpp"

export module model.scene.scene;

import model.math.vec2;
import model.scene.element;
import model.scene.point;
import model.scene.rod;
import utils.ints;
import utils.vector_map;

export class Scene final {
    VectorMap<Point> points_{};
    VectorMap<Rod> rods_{};

public:
    explicit Scene() = default;

    GET const VectorMap<Point>& points() const { return points_; }
    GET const VectorMap<Rod>& rods() const { return rods_; }

    GET const Point& point(const usize p_idx) const { return points_[p_idx]; }
    GET Point& point(const usize p_idx) { return points_[p_idx]; }

    GET const Rod& rod(const usize r_idx) const { return rods_[r_idx]; }

    // Points can be changed in place, but not added or removed this way.
    GET auto mutable_points() {
        return std::views::all(points_);
    }

    GET bool contains_point(const usize p_idx) const {
        return points_.contains_key(p_idx);
    }

    GET bool contains_rod(const usize l_idx) const {
        return rods_.contains_key(l_idx);
    }

    GET bool contains(const ElementRef element) const {
        return element.is_point() ? contains_point(element.idx) : contains_rod(element.idx);
    }

    GET bool has_rod_between(const usize p1_idx, const usize p2_idx) const {
        return std::ranges::any_of(rods_ | std::views::values, [p1_idx, p2_idx](const Rod& rod) {
            return rod.connects(p1_idx, p2_idx);
        });
    }

    GET bool can_connect(const usize p1_idx, const usize p2_idx) const {
        return p1_idx != p2_idx
            && contains_point(p1_idx)
            && contains_point(p2_idx)
            && !has_rod_between(p1_idx, p2_idx);
    }

    void restore(const Scene& snapshot) {
        points_.restore(snapshot.points_);
        rods_.restore(snapshot.rods_);
    }

    usize add_point(const Vec2 position, const double mass, const bool fixed) {
        return points_.add(Point(position, mass, fixed));
    }

    std::optional<usize> add_rod(const usize p1_idx, const usize p2_idx) {
        if (!can_connect(p1_idx, p2_idx)) {
            return std::nullopt;
        }
        return rods_.add(Rod(p1_idx, p2_idx, points_));
    }

    bool remove_point(const usize p_idx) {
        if (!contains_point(p_idx)) {
            return false;
        }

        std::vector<usize> rods_to_remove;
        for (const usize l_idx : rods_ | std::views::keys) {
            if (rods_[l_idx].contains(p_idx)) {
                rods_to_remove.push_back(l_idx);
            }
        }

        for (const usize l_idx : rods_to_remove) {
            remove_rod(l_idx);
        }

        points_.remove(p_idx);
        return true;
    }

    bool remove_rod(const usize l_idx) {
        return rods_.remove(l_idx);
    }

    bool remove(const ElementRef element) {
        return element.is_point() ? remove_point(element.idx) : remove_rod(element.idx);
    }

    void fit_rods_to_point(const usize p_idx) {
        for (Rod& rod : rods_ | std::views::values) {
            if (rod.contains(p_idx)) {
                rod.fit_to(points_);
            }
        }
    }
};
