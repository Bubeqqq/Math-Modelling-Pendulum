module;

#include <optional>

#include "utils/macros.hpp"

export module viewmodel.state.tools;

import model.view.editor_params;
import service.session;
import utils.ints;
import utils.pin;

export enum class Tool {
    Select,
    AddPoint,
    AddRod,
    Delete,
};

export class ToolsViewModel final : public PinObject {
    struct RodStart final {
        usize point_idx;
        usize scene_version;
    };

    const SimulationSession& session_;
    std::optional<RodStart> rod_start_{};

    PROPERTY(Tool, tool)
    GET_SET_PROPERTY(EditorParams, new_point_params)

public:
    explicit ToolsViewModel(const SimulationSession& session, const EditorParams& new_point_params)
        : session_(session)
        , new_point_params_(new_point_params) {}

    void set_tool(const Tool tool) {
        tool_ = tool;
        rod_start_.reset();
    }

    GET bool shows_new_point_settings() const noexcept {
        return tool_ == Tool::AddPoint;
    }

    GET std::optional<usize> rod_start() const {
        const bool valid = rod_start_.has_value()
            && rod_start_->scene_version == session_.scene_version()
            && session_.scene().contains_point(rod_start_->point_idx);
        return valid ? std::optional(rod_start_->point_idx) : std::nullopt;
    }

    void set_rod_start(const std::optional<usize> point_idx) {
        rod_start_ = point_idx.has_value()
            ? std::optional(RodStart{point_idx.value(), session_.scene_version()})
            : std::nullopt;
    }
};
