module;

#include <array>
#include <string_view>

export module model.presets;

import model.frame;
import model.vec2;

export namespace presets {

    struct Preset {
        std::string_view name;
        Frame (*create)();
    };


    Frame simple_pendulum() {
        Frame frame;
        const auto p0 = frame.add_point(Vec2{300.0, 100.0}, 0.0);
        const auto p1 = frame.add_point(Vec2{450.0, 200.0}, 1.0);
        frame.add_line(p0, p1);
        return frame;
    }

    Frame double_pendulum() {
        Frame frame;
        const auto p0 = frame.add_point(Vec2{300.0, 100.0}, 0.0);
        const auto p1 = frame.add_point(Vec2{420.0, 180.0}, 1.0);
        const auto p2 = frame.add_point(Vec2{500.0, 120.0}, 1.0);
        frame.add_line(p0, p1);
        frame.add_line(p1, p2);
        return frame;
    }

    constexpr std::array ALL{
        Preset{"Simple Pendulum", &simple_pendulum},
        Preset{"Double Pendulum", &double_pendulum},
    };

}