module;

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <vector>

export module data.presets;

import model.math.vec2;
import model.scene.scene;
import model.scene.scene_builders;
import model.scene.simulation_preset;
import utils.ints;

using namespace scene_builders;

static SimulationPreset simple_pendulum() {
    Scene scene;
    const usize anchor = add_fixed(scene, Vec2(0.0, 4.3));
    add_rope(scene, anchor, Vec2(3.0, 1.3), 1);

    return {
        .name = "Simple pendulum",
        .description = "One mass on a rigid rod.",
        .scene = scene,
    };
}

static SimulationPreset double_pendulum() {
    Scene scene;
    const usize anchor = add_fixed(scene, Vec2(0.0, 3.5));
    const usize middle = add_rope(scene, anchor, Vec2(1.6, 3.5), 1);
    add_rope(scene, middle, Vec2(2.8, 4.4), 1);

    return {
        .name = "Double pendulum",
        .description = "Two rods in series, a classic chaotic system.",
        .scene = scene,
    };
}

static SimulationPreset hanging_rope() {
    Scene scene;
    const usize anchor = add_fixed(scene, Vec2(0.0, 4.0));
    add_rope(scene, anchor, Vec2(3.5, 4.0), 14);

    return {
        .name = "Hanging rope",
        .description = "A rope made of short rods, released horizontally from a fixed point.",
        .scene = scene,
    };
}

static SimulationPreset chain_bridge() {
    Scene scene;
    const Arena arena = add_arena(scene, 4.0, 3.0);
    add_sagging_chain(scene, arena.top_left, arena.top_right, 20, 1.0);

    add_box(scene, Vec2(-1.2, 3.8), Vec2(0.8, 0.8));
    add_box(scene, Vec2(1.5, 4.1), Vec2(0.6, 0.6), 0.4);

    return {
        .name = "Chain bridge",
        .description = "A chain hanging between the tops of two walls, with boxes dropped onto it.",
        .scene = scene,
    };
}

static SimulationPreset physics_sandbox() {
    Scene scene;
    add_arena(scene, 4.0, 1.5);

    add_box(scene, Vec2(-2.6, 0.6), Vec2(0.8, 0.8));
    add_box(scene, Vec2(-2.6, 1.7), Vec2(0.6, 0.6));
    add_regular_polygon(scene, Vec2(-0.9, 1.0), 0.5, 3, false);
    add_regular_polygon(scene, Vec2(0.7, 1.2), 0.45, 8, true);
    add_box(scene, Vec2(2.5, 1.6), Vec2(1.0, 0.5), 0.5);
    add_box(scene, Vec2(2.2, 0.5), Vec2(0.3, 0.6));

    return {
        .name = "Physics sandbox",
        .description = "A floor with side walls and rigid shapes made of movable points.",
        .scene = scene,
    };
}

static SimulationPreset wrecking_ball() {
    Scene scene;
    add_arena(scene, 4.0, 3.5);

    const usize anchor = add_fixed(scene, Vec2(-1.0, 4.0));
    add_rope(scene, anchor, Vec2(-3.5, 4.0), 4, 10.0);

    add_box(scene, Vec2(-0.7, 0.45), Vec2(0.6, 0.6));
    add_box(scene, Vec2(-0.7, 1.25), Vec2(0.6, 0.6));
    add_box(scene, Vec2(-0.7, 2.05), Vec2(0.6, 0.6));

    return {
        .name = "Wrecking ball",
        .description = "A heavy mass on a rope swinging into a stack of boxes.",
        .scene = scene,
    };
}

static SimulationPreset triple_pendulum() {
    Scene scene;
    const usize anchor = add_fixed(scene, Vec2(0.0, 3.6));
    const usize first = add_rope(scene, anchor, Vec2(1.0, 3.6), 1);
    const usize second = add_rope(scene, first, Vec2(2.0, 3.9), 1);
    add_rope(scene, second, Vec2(3.0, 3.6), 1);

    return {
        .name = "Triple pendulum",
        .description = "Three rods in series; even more sensitive to the starting position than the double pendulum.",
        .scene = scene,
    };
}

static SimulationPreset hanging_net() {
    constexpr usize columns = 11;
    constexpr usize rows = 6;
    constexpr double spacing = 0.4;
    const Vec2 top_left(-2.0, 4.0);

    Scene scene;
    std::vector<usize> grid;
    for (usize row = 0; row < rows; row++) {
        for (usize column = 0; column < columns; column++) {
            const Vec2 position = top_left + Vec2(static_cast<double>(column) * spacing, -static_cast<double>(row) * spacing);
            const bool pinned = row == 0 && (column == 0 || column == columns - 1);
            grid.push_back(pinned ? add_fixed(scene, position) : add_dynamic(scene, position));
        }
    }

    for (usize row = 0; row < rows; row++) {
        for (usize column = 0; column < columns; column++) {
            const usize current = grid[row * columns + column];
            if (column + 1 < columns) scene.add_rod(current, grid[row * columns + column + 1]);
            if (row + 1 < rows) scene.add_rod(current, grid[(row + 1) * columns + column]);
        }
    }

    return {
        .name = "Hanging net",
        .description = "A net of short rods pinned at its two top corners, falling into a hanging shape.",
        .scene = scene,
    };
}

static SimulationPreset trapeze() {
    constexpr double half_width = 0.8;
    constexpr double box_height = 0.6;
    constexpr double rope_length = 2.4;
    constexpr double start_angle = 0.7;
    const Vec2 rope = rope_length * Vec2(std::sin(start_angle), -std::cos(start_angle));

    Scene scene;
    const usize left_anchor = add_fixed(scene, Vec2(-half_width, 4.2));
    const usize right_anchor = add_fixed(scene, Vec2(half_width, 4.2));

    const usize left_top = add_dynamic(scene, scene.point(left_anchor).position() + rope);
    const usize right_top = add_dynamic(scene, scene.point(right_anchor).position() + rope);
    const usize right_bottom = add_dynamic(scene, scene.point(right_top).position() + box_height * Vec2::down());
    const usize left_bottom = add_dynamic(scene, scene.point(left_top).position() + box_height * Vec2::down());
    add_closed_loop(scene, {left_top, right_top, right_bottom, left_bottom});
    scene.add_rod(left_top, right_bottom);
    scene.add_rod(right_top, left_bottom);

    scene.add_rod(left_anchor, left_top);
    scene.add_rod(right_anchor, right_top);

    return {
        .name = "Trapeze",
        .description = "A box hung on two parallel rods of equal length; it swings without tilting.",
        .scene = scene,
    };
}

static SimulationPreset funnel() {
    Scene scene;
    add_arena(scene, 4.0, 1.2);
    add_wall(scene, Vec2(-3.8, 4.2), Vec2(-0.7, 2.0));
    add_wall(scene, Vec2(3.8, 4.2), Vec2(0.7, 2.0));

    for (usize i = 0; i < 6; i++) {
        const double x = -2.6 + static_cast<double>(i) * 1.05;
        const double y = 4.0 + 0.25 * static_cast<double>(i % 2);
        if (i % 3 == 1) {
            add_regular_polygon(scene, Vec2(x, y), 0.28, 3, false);
        } else {
            add_box(scene, Vec2(x, y), Vec2(0.4, 0.4), 0.3 * static_cast<double>(i));
        }
    }

    return {
        .name = "Funnel",
        .description = "Small shapes slide down a funnel and pile up on the floor below.",
        .scene = scene,
    };
}

export namespace presets {

    const std::vector<SimulationPreset>& all() {
        static const std::vector X {
            simple_pendulum(),
            double_pendulum(),
            triple_pendulum(),
            hanging_rope(),
            hanging_net(),
            chain_bridge(),
            trapeze(),
            wrecking_ball(),
            funnel(),
            physics_sandbox(),
        };
        return X;
    }

}
