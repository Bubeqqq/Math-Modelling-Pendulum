module;

#include <optional>

#include "utils/macros.hpp"

export module viewmodel.canvas.pointer;

import model.math.vec2;
import model.scene.element;
import model.scene.point;
import model.scene.rod;
import model.view.editor_params;
import model.view.picking;
import service.drag;
import service.scene_editing;
import service.session;
import utils.ints;
import utils.pin;
import viewmodel.canvas.viewport;
import viewmodel.state.selection;
import viewmodel.state.tools;

export class PointerViewModel final : public PinObject {
    const SimulationSession& session_;
    SceneEditing& editing_;
    DragService& drag_;
    const ViewportViewModel& viewport_;
    SelectionState& selection_;
    ToolsViewModel& tools_;

    PROPERTY(Vec2, cursor)

public:
    explicit PointerViewModel(
        const SimulationSession& session,
        SceneEditing& editing,
        DragService& drag,
        const ViewportViewModel& viewport,
        SelectionState& selection,
        ToolsViewModel& tools
    )
        : session_(session)
        , editing_(editing)
        , drag_(drag)
        , viewport_(viewport)
        , selection_(selection)
        , tools_(tools) {}

    void moved(const Vec2 screen_position, const double pick_radius_px) {
        cursor_ = viewport_.to_world(screen_position);
        selection_.hover(pick(cursor_, viewport_.to_world_length(pick_radius_px)));
        drag_.move_to(cursor_);
    }

    void left() {
        selection_.hover(std::nullopt);
    }

    void pressed() {
        switch (tools_.tool()) {
            case Tool::Select: press_select(); break;
            case Tool::AddPoint: press_add_point(); break;
            case Tool::AddRod: press_add_rod(); break;
            case Tool::Delete: press_delete(); break;
        }
    }

    void released() {
        drag_.end();
    }

    void cancel() {
        if (tools_.rod_start().has_value()) {
            tools_.set_rod_start(std::nullopt);
        } else {
            selection_.select(std::nullopt);
        }
    }

private:
    GET std::optional<ElementRef> pick(const Vec2 world_position, const double search_radius) const {
        const picking::Tolerance tolerance {
            .search_radius = search_radius,
            .point_radius = Point::RADIUS,
            .rod_half_width = 0.5 * Rod::WIDTH,
        };

        if (tools_.tool() == Tool::Select || tools_.tool() == Tool::Delete) {
            return picking::nearest_element(session_.scene(), world_position, tolerance);
        }
        const auto point_idx = picking::nearest_point(session_.scene(), world_position, tolerance);
        return point_idx.has_value() ? std::optional(ElementRef::point(point_idx.value())) : std::nullopt;
    }

    void press_select() {
        selection_.select(selection_.hovered());
        if (const auto point_idx = selection_.selected_point()) {
            drag_.begin(point_idx.value(), cursor_);
        }
    }

    void press_add_point() {
        if (const auto hit = selection_.hovered()) {
            selection_.select(hit);
            return;
        }

        const EditorParams params = tools_.new_point_params();
        const auto connect_to = params.auto_connect ? selection_.selected_point() : std::nullopt;
        const usize idx = editing_.add_point(cursor_, params.new_point_mass, params.new_point_fixed, connect_to);
        selection_.select(ElementRef::point(idx));
    }

    void press_add_rod() {
        const auto hit = selection_.hovered_point();
        const auto start = tools_.rod_start();

        if (!hit.has_value() || start == hit) {
            tools_.set_rod_start(std::nullopt);
            return;
        }

        if (start.has_value()) {
            editing_.add_rod(start.value(), hit.value());
        }
        tools_.set_rod_start(hit);
        selection_.select(selection_.hovered());
    }

    void press_delete() {
        if (const auto hit = selection_.hovered()) {
            editing_.remove(hit.value());
            selection_.hover(std::nullopt);
        }
    }
};
