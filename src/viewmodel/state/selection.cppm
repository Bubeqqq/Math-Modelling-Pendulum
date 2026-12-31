module;

#include <optional>

#include "utils/macros.hpp"

export module viewmodel.state.selection;

import model.scene.element;
import service.session;
import utils.ints;
import utils.pin;

// Elements are remembered together with the scene version, so a selection never jumps
// to an element of another scene that happens to have the same id.
export class SelectionState final : public PinObject {
    struct Tracked final {
        ElementRef element;
        usize scene_version;
    };

    const SimulationSession& session_;
    std::optional<Tracked> selected_{};
    std::optional<Tracked> hovered_{};

public:
    explicit SelectionState(const SimulationSession& session)
        : session_(session) {}

    GET std::optional<ElementRef> selected() const {
        return still_valid(selected_);
    }

    GET std::optional<ElementRef> hovered() const {
        return still_valid(hovered_);
    }

    GET std::optional<usize> selected_point() const {
        return as_point(selected());
    }

    GET std::optional<usize> hovered_point() const {
        return as_point(hovered());
    }

    void select(const std::optional<ElementRef> element) {
        selected_ = track(element);
    }

    void hover(const std::optional<ElementRef> element) {
        hovered_ = track(element);
    }

private:
    GET std::optional<Tracked> track(const std::optional<ElementRef> element) const {
        if (!element.has_value()) return std::nullopt;
        return Tracked{element.value(), session_.scene_version()};
    }

    GET std::optional<ElementRef> still_valid(const std::optional<Tracked> tracked) const {
        const bool valid = tracked.has_value()
            && tracked->scene_version == session_.scene_version()
            && session_.scene().contains(tracked->element);
        return valid ? std::optional(tracked->element) : std::nullopt;
    }

    static std::optional<usize> as_point(const std::optional<ElementRef> element) {
        return element.has_value() && element->is_point() ? std::optional(element->idx) : std::nullopt;
    }
};
