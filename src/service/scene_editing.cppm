module;

#include <optional>

export module service.scene_editing;

import model.math.vec2;
import model.scene.element;
import model.scene.scene;
import service.session;
import utils.ints;
import utils.pin;

export class SceneEditing final : public PinObject {
    SimulationSession& session_;

public:
    explicit SceneEditing(SimulationSession& session)
        : session_(session) {}

    usize add_point(const Vec2 position, const double mass, const bool fixed, const std::optional<usize> connect_to) {
        const usize idx = scene().add_point(position, mass, fixed);
        if (connect_to.has_value()) {
            scene().add_rod(connect_to.value(), idx);
        }
        return idx;
    }

    std::optional<usize> add_rod(const usize p1_idx, const usize p2_idx) {
        return scene().add_rod(p1_idx, p2_idx);
    }

    bool remove(const ElementRef element) {
        return scene().remove(element);
    }

    void set_point_position(const usize idx, const Vec2 position) {
        if (!scene().contains_point(idx)) return;

        scene().point(idx).set_position(position);
        if (!session_.is_running()) {
            scene().fit_rods_to_point(idx);
        }
    }

    void set_point_mass(const usize idx, const double mass) {
        if (scene().contains_point(idx)) {
            scene().point(idx).set_mass(mass);
        }
    }

    void set_point_fixed(const usize idx, const bool fixed) {
        if (scene().contains_point(idx)) {
            scene().point(idx).set_fixed(fixed);
        }
    }

private:
    Scene& scene() {
        return session_.editable_scene();
    }
};
