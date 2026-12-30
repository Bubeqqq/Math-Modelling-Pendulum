module;

#include <optional>

#include "utils/macros.hpp"

export module service.pendulum_vm;

import model.line;
import model.frame;
import model.structs;
import model.point;
import model.vec2;
import utils.ints;
import utils.pin;
import utils.vector_map;

export constexpr usize NO_GRAB_IDX = ~usize{};

#define $_GET_SET_DEF(type, name) \
    GET virtual type name() const = 0; \
    virtual void set_##name(type value) = 0;

#define $_COLLECTION_PARTIAL_DEF(type, name) \
    GET virtual const VectorMap<type>& name##s() const = 0; \
    GET virtual bool contains_##name(usize idx) const = 0; \
    virtual bool remove_##name(usize idx) = 0;

export class PendulumViewModel : public PinObject {
public:
    $_GET_SET_DEF(bool, enabled)
    $_GET_SET_DEF(usize, point_grab_idx)
    $_GET_SET_DEF(usize, line_grab_idx)
    $_GET_SET_DEF(Vec2, mouse_pos)
    $_GET_SET_DEF(std::optional<usize>, drag_idx)

    $_COLLECTION_PARTIAL_DEF(Point, point)
    $_COLLECTION_PARTIAL_DEF(Line, line)

    virtual usize add_point(Vec2 position, double inverse_mass) = 0;
    virtual usize add_line(usize p1_idx, usize p2_idx) = 0;

    virtual void replace_params(const SimulationParams& params) = 0;
    virtual void replace_frame(const Frame& frame) = 0;
    virtual bool move_point(usize idx, Vec2 position) = 0;

    virtual void update(double dt) = 0;
};
