module;

#include <format>
#include <string>

#include <imgui.h>

export module gui.points_table;

import gui.palette;
import gui.widgets;
import model.element;
import model.point;
import model.vec2;
import service.editor;
import service.pendulum_vm;
import utils.ints;
import utils.pin;

constexpr float TABLE_HEIGHT = 180.0f;

export class PointsTable final : public PinObject {
    const PendulumViewModel& view_model_;
    Editor& editor_;

public:
    explicit PointsTable(const PendulumViewModel& view_model, Editor& editor)
        : view_model_(view_model)
        , editor_(editor) {}

    void render() {
        widgets::section("POINTS");

        constexpr ImGuiTableFlags table_flags =
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersOuter |
            ImGuiTableFlags_BordersInnerV |
            ImGuiTableFlags_ScrollY;

        if (!ImGui::BeginTable("##PointsTable", 4, table_flags, ImVec2(-1.0f, TABLE_HEIGHT))) return;

        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 42.0f);
        ImGui::TableSetupColumn("X", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Y", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 60.0f);
        ImGui::TableHeadersRow();

        const auto selection = editor_.selection();
        for (const auto& [idx, point] : view_model_.frame().points()) {
            render_row(idx, point, selection == ElementRef::point(idx));
        }

        ImGui::EndTable();
    }

private:
    void render_row(const usize idx, const Point& point, const bool is_selected) {
        ImGui::TableNextRow();
        ImGui::PushID(static_cast<int>(idx));

        ImGui::TableSetColumnIndex(0);
        const std::string label = std::format("#{}", idx);
        if (ImGui::Selectable(label.c_str(), is_selected, ImGuiSelectableFlags_SpanAllColumns)) {
            editor_.select(ElementRef::point(idx));
        }

        ImGui::TableSetColumnIndex(1);
        ImGui::Text("%.1f", point.position().x);

        ImGui::TableSetColumnIndex(2);
        ImGui::Text("%.1f", point.position().y);

        ImGui::TableSetColumnIndex(3);
        if (point.fixed()) {
            ImGui::TextColored(palette::FIXED_TEXT, "Fixed");
        } else {
            ImGui::TextColored(palette::DYNAMIC_TEXT, "Dynamic");
        }

        ImGui::PopID();
    }
};
