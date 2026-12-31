module;

#include <array>
#include <numbers>
#include <vector>

export module model.scene.scene_builders;

import model.math.vec2;
import model.scene.scene;
import utils.ints;

export namespace scene_builders {

    constexpr double DEFAULT_MASS = 1.0;

    usize add_fixed(Scene& scene, const Vec2 position) {
        return scene.add_point(position, DEFAULT_MASS, true);
    }

    usize add_dynamic(Scene& scene, const Vec2 position, const double mass = DEFAULT_MASS) {
        return scene.add_point(position, mass, false);
    }

    struct Arena final {
        usize top_left;
        usize top_right;
    };

    Arena add_arena(Scene& scene, const double half_width, const double wall_height) {
        const usize top_left = add_fixed(scene, Vec2(-half_width, wall_height));
        const usize bottom_left = add_fixed(scene, Vec2(-half_width, 0.0));
        const usize bottom_right = add_fixed(scene, Vec2(half_width, 0.0));
        const usize top_right = add_fixed(scene, Vec2(half_width, wall_height));

        scene.add_rod(top_left, bottom_left);
        scene.add_rod(bottom_left, bottom_right);
        scene.add_rod(bottom_right, top_right);

        return {top_left, top_right};
    }

    void add_wall(Scene& scene, const Vec2 from, const Vec2 to) {
        scene.add_rod(add_fixed(scene, from), add_fixed(scene, to));
    }

    void add_closed_loop(Scene& scene, const std::vector<usize>& points) {
        for (usize i = 0; i < points.size(); i++) {
            scene.add_rod(points[i], points[(i + 1) % points.size()]);
        }
    }

    void add_box(Scene& scene, const Vec2 center, const Vec2 size, const double angle = 0.0) {
        const Vec2 half = size / 2.0;
        const std::array<Vec2, 4> offsets {{
            {-half.x, -half.y},
            {half.x, -half.y},
            {half.x, half.y},
            {-half.x, half.y},
        }};

        std::vector<usize> corners;
        for (const Vec2 offset : offsets) {
            corners.push_back(add_dynamic(scene, center + offset.rotate(angle)));
        }

        add_closed_loop(scene, corners);
        scene.add_rod(corners[0], corners[2]);
        scene.add_rod(corners[1], corners[3]);
    }

    void add_regular_polygon(Scene& scene, const Vec2 center, const double radius, const usize sides, const bool with_hub) {
        std::vector<usize> rim;
        for (usize i = 0; i < sides; i++) {
            const double angle = 2.0 * std::numbers::pi * static_cast<double>(i) / static_cast<double>(sides);
            rim.push_back(add_dynamic(scene, center + Vec2(radius, 0.0).rotate(angle)));
        }

        add_closed_loop(scene, rim);

        if (with_hub) {
            const usize hub = add_dynamic(scene, center);
            for (const usize spoke_end : rim) {
                scene.add_rod(hub, spoke_end);
            }
        }
    }

    usize add_rope(Scene& scene, const usize start, const Vec2 end, const usize segments, const double end_mass = DEFAULT_MASS) {
        const Vec2 begin = scene.point(start).position();

        usize last = start;
        for (usize i = 1; i <= segments; i++) {
            const double t = static_cast<double>(i) / static_cast<double>(segments);
            const double mass = i == segments ? end_mass : DEFAULT_MASS;
            const usize current = add_dynamic(scene, begin + t * (end - begin), mass);
            scene.add_rod(last, current);
            last = current;
        }
        return last;
    }

    void add_sagging_chain(Scene& scene, const usize left, const usize right, const usize segments, const double sag) {
        const Vec2 begin = scene.point(left).position();
        const Vec2 end = scene.point(right).position();

        usize last = left;
        for (usize i = 1; i < segments; i++) {
            const double t = static_cast<double>(i) / static_cast<double>(segments);
            const double dip = sag * 4.0 * t * (1.0 - t);
            const usize current = add_dynamic(scene, begin + t * (end - begin) + dip * Vec2::down());
            scene.add_rod(last, current);
            last = current;
        }
        scene.add_rod(last, right);
    }

}
