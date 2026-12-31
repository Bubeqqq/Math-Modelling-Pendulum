module;

#include <cmath>
#include <unordered_map>
#include <vector>

export module model.collision.spatial_hash;

import model.math.vec2;
import utils.ints;

struct Cell final {
    i64 x;
    i64 y;
};

// Uniform grid of ids. With cells at least as large as the reach of a query, everything within reach
// of a position lies in the 3×3 cells around it.
export class SpatialHash final {
    double cell_size_ = 1.0;
    std::unordered_map<i64, std::vector<usize>> ids_by_cell_{};

public:
    void reset(const double cell_size) {
        cell_size_ = cell_size;
        ids_by_cell_.clear();
    }

    void insert_point(const usize id, const Vec2 position) {
        ids_by_cell_[key(cell_of(position))].push_back(id);
    }

    // The segment is sampled twice per cell size, so it lands in every cell it crosses.
    void insert_segment(const usize id, const Vec2 start, const Vec2 end) {
        const double length = (end - start).length();
        const auto steps = static_cast<usize>(std::ceil(2.0 * length / cell_size_));

        i64 last_key = 0;
        for (usize i = 0; i <= steps; i++) {
            const double t = steps == 0 ? 0.0 : static_cast<double>(i) / static_cast<double>(steps);
            const i64 cell_key = key(cell_of(start + t * (end - start)));
            if (i > 0 && cell_key == last_key) continue;

            std::vector<usize>& ids = ids_by_cell_[cell_key];
            if (ids.empty() || ids.back() != id) {
                ids.push_back(id);
            }
            last_key = cell_key;
        }
    }

    template <typename Visit>
    void for_each_near(const Vec2 position, Visit visit) const {
        const Cell center = cell_of(position);
        for (i64 dx = -1; dx <= 1; dx++) {
            for (i64 dy = -1; dy <= 1; dy++) {
                const auto found = ids_by_cell_.find(key({center.x + dx, center.y + dy}));
                if (found == ids_by_cell_.end()) continue;

                for (const usize id : found->second) visit(id);
            }
        }
    }

private:
    static i64 key(const Cell cell) {
        return (cell.x << 32) ^ (cell.y & 0xFFFFFFFF);
    }

    Cell cell_of(const Vec2 position) const {
        return {
            static_cast<i64>(std::floor(position.x / cell_size_)),
            static_cast<i64>(std::floor(position.y / cell_size_)),
        };
    }
};
