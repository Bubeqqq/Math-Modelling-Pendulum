module;

#include <optional>
#include <vector>

#include "utils/macros.hpp"

export module viewmodel.panels.element_lists;

import model.math.vec2;
import model.scene.element;
import service.session;
import utils.ints;
import utils.pin;
import viewmodel.state.selection;

export struct PointRow final {
    usize idx;
    Vec2 position;
    bool fixed;
    bool selected;
};

export struct RodRow final {
    usize idx;
    usize p1_idx;
    usize p2_idx;
    double length;
    bool selected;
};

export class ElementListsViewModel final : public PinObject {
    const SimulationSession& session_;
    SelectionState& selection_;

public:
    explicit ElementListsViewModel(const SimulationSession& session, SelectionState& selection)
        : session_(session)
        , selection_(selection) {}

    GET std::vector<PointRow> point_rows() const {
        std::vector<PointRow> rows;
        for (const auto& [idx, point] : session_.scene().points()) {
            rows.push_back({idx, point.position(), point.fixed(), selection_.selected() == ElementRef::point(idx)});
        }
        return rows;
    }

    GET std::vector<RodRow> rod_rows() const {
        std::vector<RodRow> rows;
        for (const auto& [idx, rod] : session_.scene().rods()) {
            rows.push_back({idx, rod.p1_idx(), rod.p2_idx(), rod.target_length(), selection_.selected() == ElementRef::rod(idx)});
        }
        return rows;
    }

    void select_point(const usize idx) {
        selection_.select(ElementRef::point(idx));
    }

    void select_rod(const usize idx) {
        selection_.select(ElementRef::rod(idx));
    }
};
