module;

#include <optional>
#include <string>
#include <vector>

#include "utils/macros.hpp"

export module viewmodel.panels.presets;

import model.scene.simulation_preset;
import service.session;
import utils.ints;
import utils.pin;
import viewmodel.canvas.viewport;

export class PresetsViewModel final : public PinObject {
    SimulationSession& session_;
    ViewportViewModel& viewport_;
    const std::vector<SimulationPreset>& presets_;

    PROPERTY(std::optional<usize>, chosen)

public:
    explicit PresetsViewModel(SimulationSession& session, ViewportViewModel& viewport, const std::vector<SimulationPreset>& presets)
        : session_(session)
        , viewport_(viewport)
        , presets_(presets) {}

    GET usize count() const { return presets_.size(); }
    GET const std::string& name(const usize idx) const { return presets_[idx].name; }
    GET const std::string& description(const usize idx) const { return presets_[idx].description; }

    void open_picker() {
        chosen_ = loaded_index();
    }

    void choose(const usize idx) {
        chosen_ = idx;
    }

    void load_chosen() {
        if (!chosen_.has_value()) return;

        session_.load_preset(presets_[chosen_.value()]);
        viewport_.reset();
    }

    void clear_scene() {
        session_.clear_scene();
    }

private:
    GET std::optional<usize> loaded_index() const {
        for (usize i = 0; i < presets_.size(); i++) {
            if (&presets_[i] == session_.loaded_preset()) return i;
        }
        return std::nullopt;
    }
};
