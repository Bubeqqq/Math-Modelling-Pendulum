module;

#include <algorithm>
#include <vector>

#include "utils/macros.hpp"

export module model.collision.contact_pairs;

import model.collision.contact_distance;
import model.collision.spatial_hash;
import model.math.geometry;
import model.scene.point;
import model.scene.rod;
import model.scene.scene;
import model.stepping.step_start;
import utils.ints;

export struct PointPair final {
    Point* p1;
    Point* p2;
};

export struct PointRodPair final {
    Point* point;
    Point* rod_p1;
    Point* rod_p2;
};

// The pairs of points and the point–rod pairs that may come into contact during one step.
export class ContactPairs final {
    SpatialHash points_{};
    SpatialHash rods_{};
    std::vector<usize> nearby_{};

    std::vector<PointPair> point_pairs_{};
    std::vector<PointRodPair> point_rod_pairs_{};

public:
    GET const std::vector<PointPair>& point_pairs() const noexcept {
        return point_pairs_;
    }

    GET const std::vector<PointRodPair>& point_rod_pairs() const noexcept {
        return point_rod_pairs_;
    }

    // Pairs are searched a little beyond the contact distance, so that they still cover the contacts
    // after the constraints have moved the points during the step.
    void find(const Scene& scene, const StepStart& step_start) {
        const double margin = 2.0 * step_start.longest_travel() + 0.5 * contact_distance::point_point();
        const double point_point_reach = contact_distance::point_point() + margin;
        const double point_rod_reach = contact_distance::point_rod() + margin;
        const double cell_size = std::max(point_point_reach, point_rod_reach);

        points_.reset(cell_size);
        rods_.reset(cell_size);
        point_pairs_.clear();
        point_rod_pairs_.clear();

        for (const auto& [idx, point] : scene.points()) {
            points_.insert_point(idx, point.position());
        }
        for (const auto& [idx, rod] : scene.rods()) {
            rods_.insert_segment(idx, scene.point(rod.p1_idx()).position(), scene.point(rod.p2_idx()).position());
        }

        find_point_pairs(step_start, point_point_reach);
        find_point_rod_pairs(scene, step_start, point_rod_reach);
    }

private:
    void find_point_pairs(const StepStart& step_start, const double reach) {
        for (usize i = 0; i < step_start.ids().size(); i++) {
            const usize idx = step_start.ids()[i];
            Point& point = step_start.points()[i].point();

            nearby_.clear();
            points_.for_each_near(point.position(), [&](const usize other) {
                if (other > idx) nearby_.push_back(other);
            });
            std::ranges::sort(nearby_);

            for (const usize other : nearby_) {
                Point& other_point = step_start.of(other).point();
                if ((other_point.position() - point.position()).length() < reach) {
                    point_pairs_.push_back({&point, &other_point});
                }
            }
        }
    }

    void find_point_rod_pairs(const Scene& scene, const StepStart& step_start, const double reach) {
        for (usize i = 0; i < step_start.ids().size(); i++) {
            const usize idx = step_start.ids()[i];
            Point& point = step_start.points()[i].point();

            nearby_.clear();
            rods_.for_each_near(point.position(), [&](const usize rod_idx) {
                nearby_.push_back(rod_idx);
            });
            std::ranges::sort(nearby_);
            const auto duplicates = std::ranges::unique(nearby_);
            nearby_.erase(duplicates.begin(), duplicates.end());

            for (const usize rod_idx : nearby_) {
                const Rod& rod = scene.rod(rod_idx);
                if (rod.contains(idx)) continue;

                Point& rod_p1 = step_start.of(rod.p1_idx()).point();
                Point& rod_p2 = step_start.of(rod.p2_idx()).point();
                if (geometry::distance_to_segment(point.position(), rod_p1.position(), rod_p2.position()) < reach) {
                    point_rod_pairs_.push_back({&point, &rod_p1, &rod_p2});
                }
            }
        }
    }
};
