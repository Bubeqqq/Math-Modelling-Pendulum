module;

#include <format>
#include <string>

#include "utils/macros.hpp"

export module viewmodel.canvas.overlay;

import model.math.vec2;
import model.simulation_state;
import service.session;
import service.settings;
import utils.pin;
import viewmodel.canvas.pointer;
import viewmodel.state.tools;

export class OverlayViewModel final : public PinObject {
    const SimulationSession& session_;
    const SimulationSettings& settings_;
    const ToolsViewModel& tools_;
    const PointerViewModel& pointer_;

public:
    explicit OverlayViewModel(
        const SimulationSession& session,
        const SimulationSettings& settings,
        const ToolsViewModel& tools,
        const PointerViewModel& pointer
    )
        : session_(session)
        , settings_(settings)
        , tools_(tools)
        , pointer_(pointer) {}

    GET SimulationState state() const { return session_.state(); }
    GET double real_speed() const { return session_.real_speed(); }
    GET double target_speed() const { return settings_.time().speed; }
    GET Vec2 cursor() const { return pointer_.cursor(); }

    GET std::string tool_hint() const {
        switch (tools_.tool()) {
            case Tool::Select:
                return "Select: click a point or a rod to select it, drag a point to move it";
            case Tool::AddPoint:
                return "Point: click empty space to add a point, click a point to select it";
            case Tool::AddRod:
                if (const auto start = tools_.rod_start()) {
                    return std::format("Rod: click a point to connect it with #{}   (RMB / Esc: cancel)", start.value());
                }
                return "Rod: click the first point";
            case Tool::Delete:
                return "Delete: click the highlighted point or rod to remove it";
        }
        return {};
    }
};
