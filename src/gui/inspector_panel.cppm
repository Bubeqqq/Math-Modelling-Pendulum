module;

#include <format>

#include <imgui.h>

export module gui.inspector_panel;

import gui.widgets;
import model.element;
import model.line;
import model.point;
import model.structs;
import model.vec2;
import service.editor;
import service.pendulum_vm;
import utils.ints;
import utils.pin;

constexpr double MIN_MASS = 0.1;
constexpr double MAX_MASS = 100.0;
constexpr double COORDINATE_LIMIT = 1.0e6;

export class InspectorPanel final : public PinObject {
    PendulumViewModel& view_model_;
    Editor& editor_;

public:
    explicit InspectorPanel(PendulumViewModel& view_model, Editor& editor)
        : view_model_(view_model)
        , editor_(editor) {}

    void render_selection() {
        widgets::section("SELECTION");
        ImGui::PushID("Selection");
        render_selected_element();
        ImGui::PopID();
    }

    void render_new_point() {
        widgets::section("NEW POINT");
        ImGui::PushID("NewPoint");
        render_new_point_params();
        ImGui::PopID();
    }

private:
    void render_selected_element() {
        const auto selection = editor_.selection();
        if (!selection.has_value()) {
            ImGui::TextDisabled("Nothing selected");
            return;
        }

        if (selection->is_point()) {
            render_point(selection->idx);
        } else {
            render_line(selection->idx);
        }

        ImGui::Spacing();
        if (ImGui::Button("Delete (Del)", ImVec2(-1.0f, 0.0f))) {
            editor_.delete_selection();
        }
    }

    void render_new_point_params() {
        EditorParams params = editor_.params();
        bool changed = false;

        changed |= ImGui::Checkbox("Fixed", &params.new_point_fixed);
        changed |= ImGui::Checkbox("Connect to selected point", &params.auto_connect);

        ImGui::BeginDisabled(params.new_point_fixed);
        changed |= widgets::drag_double("Mass", params.new_point_mass, 0.05f, MIN_MASS, MAX_MASS, "%.2f");
        ImGui::EndDisabled();

        if (changed) {
            editor_.set_params(params);
        }
    }

    void render_point(const usize idx) {
        const Point& point = view_model_.frame().points()[idx];
        Vec2 position = point.position();
        double mass = point.mass();
        bool fixed = point.fixed();

        ImGui::TextUnformatted(std::format("Point #{}", idx).c_str());

        bool moved = with_undo(widgets::drag_double("X", position.x, 1.0f, -COORDINATE_LIMIT, COORDINATE_LIMIT, "%.1f"));
        moved |= with_undo(widgets::drag_double("Y", position.y, 1.0f, -COORDINATE_LIMIT, COORDINATE_LIMIT, "%.1f"));
        if (moved) {
            view_model_.set_point_position(idx, position);
        }

        if (with_undo(ImGui::Checkbox("Fixed", &fixed))) {
            view_model_.set_point_fixed(idx, fixed);
        }

        ImGui::BeginDisabled(fixed);
        if (with_undo(widgets::drag_double("Mass", mass, 0.05f, MIN_MASS, MAX_MASS, "%.2f"))) {
            view_model_.set_point_mass(idx, mass);
        }
        ImGui::EndDisabled();
    }

    void render_line(const usize idx) const {
        const Line& line = view_model_.frame().lines()[idx];

        ImGui::TextUnformatted(std::format("Rod #{}", idx).c_str());
        ImGui::TextUnformatted(std::format("Connects #{} and #{}", line.p1_idx(), line.p2_idx()).c_str());
        ImGui::TextUnformatted(std::format("Length: {:.1f}", line.target_length()).c_str());
    }

    bool with_undo(const bool changed) {
        if (ImGui::IsItemActivated()) {
            view_model_.save_undo_point();
        }
        return changed;
    }
};
