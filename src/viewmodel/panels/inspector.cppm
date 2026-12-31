module;

#include <optional>

#include "utils/macros.hpp"

export module viewmodel.panels.inspector;

import model.math.vec2;
import model.scene.point;
import model.scene.rod;
import model.view.editor_params;
import service.scene_editing;
import service.session;
import utils.ints;
import utils.pin;
import viewmodel.state.selection;
import viewmodel.state.tools;

export struct PointDetails final {
    usize idx;
    Vec2 position;
    double mass;
    bool fixed;
};

export struct RodDetails final {
    usize idx;
    usize p1_idx;
    usize p2_idx;
    double length;
};

export class InspectorViewModel final : public PinObject {
    const SimulationSession& session_;
    SceneEditing& editing_;
    SelectionState& selection_;
    ToolsViewModel& tools_;

public:
    explicit InspectorViewModel(
        const SimulationSession& session,
        SceneEditing& editing,
        SelectionState& selection,
        ToolsViewModel& tools
    )
        : session_(session)
        , editing_(editing)
        , selection_(selection)
        , tools_(tools) {}

    GET std::optional<PointDetails> selected_point() const {
        const auto idx = selection_.selected_point();
        if (!idx.has_value()) return std::nullopt;

        const Point& point = session_.scene().point(idx.value());
        return PointDetails{idx.value(), point.position(), point.mass(), point.fixed()};
    }

    GET std::optional<RodDetails> selected_rod() const {
        const auto selected = selection_.selected();
        if (!selected.has_value() || !selected->is_rod()) return std::nullopt;

        const Rod& rod = session_.scene().rod(selected->idx);
        return RodDetails{selected->idx, rod.p1_idx(), rod.p2_idx(), rod.target_length()};
    }

    void set_position(const Vec2 position) {
        if (const auto idx = selection_.selected_point()) editing_.set_point_position(idx.value(), position);
    }

    void set_mass(const double mass) {
        if (const auto idx = selection_.selected_point()) editing_.set_point_mass(idx.value(), mass);
    }

    void set_fixed(const bool fixed) {
        if (const auto idx = selection_.selected_point()) editing_.set_point_fixed(idx.value(), fixed);
    }

    void delete_selected() {
        if (const auto selected = selection_.selected()) {
            editing_.remove(selected.value());
            selection_.select(std::nullopt);
        }
    }

    GET bool shows_new_point_settings() const { return tools_.shows_new_point_settings(); }
    GET EditorParams new_point_params() const { return tools_.new_point_params(); }
    void set_new_point_params(const EditorParams& params) { tools_.set_new_point_params(params); }
};
