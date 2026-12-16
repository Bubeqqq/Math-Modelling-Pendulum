module;

#include <optional>
#include <span>

export module vm.pendulum;

import utils.ints;

export struct PointData final {
    uid id = 0;
    float x = 0.0f;
    float y = 0.0f;
};

export struct LineData final {
    uid id = 0;
    uid point_a_id = 0;
    uid point_b_id = 0;
};

export class IPendulumViewModel {
public:
    virtual ~IPendulumViewModel() = default;

    [[nodiscard]] virtual std::span<const PointData> points() const noexcept = 0;
    [[nodiscard]] virtual std::span<const LineData> connections() const noexcept = 0;

    [[nodiscard]] virtual std::optional<uid> selected_point_id() const noexcept = 0;
    [[nodiscard]] virtual std::optional<uid> selected_connection_id() const noexcept = 0;

    virtual void select_point(uid id) = 0;
    virtual void select_connection(uid id) = 0;
    virtual void clear_selection() = 0;

    virtual uid add_point(float x, float y) = 0;
    virtual void remove_point(uid id) = 0;
    virtual void set_point_position(uid id, float x, float y) = 0;

    virtual uid add_connection(uid point_a_id, uid point_b_id) = 0;
    virtual void remove_connection(uid id) = 0;

    [[nodiscard]] virtual bool is_running() const noexcept = 0;
    virtual void start() = 0;
    virtual void stop() = 0;
    virtual void update(float dt) = 0;
};
