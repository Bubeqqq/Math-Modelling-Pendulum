module;

#include <format>

#include <imgui.h>

export module gui.panels.inspector_panel;

import gui.common.palette;
import gui.common.widgets;
import model.math.vec2;
import model.view.editor_params;
import utils.pin;
import viewmodel.panels.inspector;

constexpr widgets::Range<double> MASS_RANGE{0.1, 100.0, true};
constexpr const char* POSITION_HELP = "Position of the point in meters. The Y axis points up.";
constexpr const char* FIXED_HELP = "A fixed point never moves on its own: gravity, rods and collisions do not affect it.";
constexpr const char* MASS_HELP =
    "Inertia of the point. Rods and collisions move a heavier point less than a lighter one. "
    "Gravity accelerates all masses equally, so mass alone does not change how fast a point falls. "
    "Fixed points ignore it.";

export class InspectorPanel final : public PinObject {
    InspectorViewModel& inspector_;

public:
    static constexpr float WIDTH = 260.0f;

    explicit InspectorPanel(InspectorViewModel& inspector)
        : inspector_(inspector) {}

    void render() {
        if (widgets::begin_side_panel("##Inspector", WIDTH, palette::SIDEBAR_BACKGROUND)) {
            render_selection();
            if (inspector_.shows_new_point_settings()) {
                render_new_point();
            }
        }
        widgets::end_side_panel();
    }

private:
    void render_selection() {
        widgets::section("SELECTION");
        ImGui::PushID("Selection");

        const auto point = inspector_.selected_point();
        const auto rod = inspector_.selected_rod();

        if (point.has_value() || rod.has_value()) {
            if (point.has_value()) {
                render_point(point.value());
            } else {
                render_rod(rod.value());
            }

            ImGui::Spacing();
            if (ImGui::Button("Delete (Del)", ImVec2(-1.0f, 0.0f))) {
                inspector_.delete_selected();
            }
        } else {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("Nothing selected. Click a point or a rod with the Select tool.");
            ImGui::PopTextWrapPos();
        }

        ImGui::PopID();
    }

    void render_new_point() {
        widgets::section("NEW POINT");
        ImGui::PushID("NewPoint");

        EditorParams params = inspector_.new_point_params();
        bool changed = false;

        changed |= widgets::checkbox("Fixed", FIXED_HELP, params.new_point_fixed);

        ImGui::BeginDisabled(params.new_point_fixed);
        changed |= widgets::slider("Mass [kg]", MASS_HELP, params.new_point_mass, MASS_RANGE, "%.2f");
        ImGui::EndDisabled();

        changed |= widgets::checkbox(
            "Connect to selected point",
            "A new point added with the Point tool is joined by a rod to the currently selected point.",
            params.auto_connect
        );

        if (changed) {
            inspector_.set_new_point_params(params);
        }

        ImGui::PopID();
    }

    void render_point(PointDetails point) {
        ImGui::TextUnformatted(std::format("Point #{}", point.idx).c_str());

        if (widgets::vec2_input("Position [m]", POSITION_HELP, point.position.x, point.position.y, "%.3f")) {
            inspector_.set_position(point.position);
        }

        if (widgets::checkbox("Fixed", FIXED_HELP, point.fixed)) {
            inspector_.set_fixed(point.fixed);
        }

        ImGui::BeginDisabled(point.fixed);
        if (widgets::slider("Mass [kg]", MASS_HELP, point.mass, MASS_RANGE, "%.2f")) {
            inspector_.set_mass(point.mass);
        }
        ImGui::EndDisabled();
    }

    static void render_rod(const RodDetails& rod) {
        ImGui::TextUnformatted(std::format("Rod #{}", rod.idx).c_str());
        ImGui::TextUnformatted(std::format("Connects #{} and #{}", rod.p1_idx, rod.p2_idx).c_str());
        ImGui::TextUnformatted(std::format("Length: {:.3f} m", rod.length).c_str());
    }
};
