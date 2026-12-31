module;

#include <optional>
#include <vector>

#include "utils/macros.hpp"

export module viewmodel.canvas.scene_drawing;

import model.math.vec2;
import model.scene.element;
import model.scene.point;
import model.scene.rod;
import model.scene.scene;
import service.drag;
import service.session;
import utils.pin;
import viewmodel.canvas.pointer;
import viewmodel.state.selection;
import viewmodel.state.tools;

export enum class Highlight {
    None,
    Hovered,
    Selected,
    Doomed,
};

export struct PointShape final {
    Vec2 position;
    bool fixed;
    bool pulled;
    Highlight highlight;
};

export struct RodShape final {
    Vec2 start;
    Vec2 end;
    Highlight highlight;
};

export struct Segment final {
    Vec2 start;
    Vec2 end;
};

export class SceneDrawingViewModel final : public PinObject {
    const SimulationSession& session_;
    const DragService& drag_;
    const SelectionState& selection_;
    const ToolsViewModel& tools_;
    const PointerViewModel& pointer_;

public:
    explicit SceneDrawingViewModel(
        const SimulationSession& session,
        const DragService& drag,
        const SelectionState& selection,
        const ToolsViewModel& tools,
        const PointerViewModel& pointer
    )
        : session_(session)
        , drag_(drag)
        , selection_(selection)
        , tools_(tools)
        , pointer_(pointer) {}

    GET double point_radius() const { return Point::RADIUS; }
    GET double rod_width() const { return Rod::WIDTH; }

    GET std::vector<PointShape> point_shapes() const {
        const auto pulled = drag_.pull();

        std::vector<PointShape> shapes;
        for (const auto& [idx, point] : scene().points()) {
            const bool is_pulled = pulled.has_value() && pulled->point_idx == idx;
            shapes.push_back({point.position(), point.fixed(), is_pulled, highlight(ElementRef::point(idx))});
        }
        return shapes;
    }

    GET std::vector<RodShape> rod_shapes() const {
        std::vector<RodShape> shapes;
        for (const auto& [idx, rod] : scene().rods()) {
            shapes.push_back({
                scene().point(rod.p1_idx()).position(),
                scene().point(rod.p2_idx()).position(),
                highlight(ElementRef::rod(idx)),
            });
        }
        return shapes;
    }

    GET std::optional<Segment> pending_rod() const {
        const auto start = tools_.rod_start();
        if (!start.has_value()) return std::nullopt;
        return Segment{scene().point(start.value()).position(), pointer_.cursor()};
    }

    GET std::optional<Segment> pull_line() const {
        const auto pull = drag_.pull();
        if (!pull.has_value()) return std::nullopt;
        return Segment{scene().point(pull->point_idx).position(), pull->target};
    }

private:
    GET const Scene& scene() const {
        return session_.scene();
    }

    GET Highlight highlight(const ElementRef element) const {
        if (is_doomed(element)) return Highlight::Doomed;
        if (selection_.selected() == element) return Highlight::Selected;
        if (selection_.hovered() == element) return Highlight::Hovered;
        return Highlight::None;
    }

    GET bool is_doomed(const ElementRef element) const {
        const auto target = tools_.tool() == Tool::Delete ? selection_.hovered() : std::nullopt;
        if (!target.has_value()) return false;
        if (target == element) return true;

        const bool removed_with_point = element.is_rod() && target->is_point();
        return removed_with_point && scene().rod(element.idx).contains(target->idx);
    }
};
