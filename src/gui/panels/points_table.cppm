module;

#include <format>
#include <string>

#include <imgui.h>

export module gui.panels.points_table;

import gui.common.palette;
import gui.common.widgets;
import utils.pin;
import viewmodel.panels.element_lists;

constexpr float TABLE_HEIGHT = 180.0f;

export class PointsTable final : public PinObject {
    ElementListsViewModel& lists_;

public:
    explicit PointsTable(ElementListsViewModel& lists)
        : lists_(lists) {}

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

        for (const PointRow& row : lists_.point_rows()) {
            render_row(row);
        }

        ImGui::EndTable();
    }

private:
    void render_row(const PointRow& row) {
        ImGui::TableNextRow();
        ImGui::PushID(static_cast<int>(row.idx));

        ImGui::TableSetColumnIndex(0);
        const std::string label = std::format("#{}", row.idx);
        if (ImGui::Selectable(label.c_str(), row.selected, ImGuiSelectableFlags_SpanAllColumns)) {
            lists_.select_point(row.idx);
        }

        ImGui::TableSetColumnIndex(1);
        ImGui::Text("%.2f", row.position.x);

        ImGui::TableSetColumnIndex(2);
        ImGui::Text("%.2f", row.position.y);

        ImGui::TableSetColumnIndex(3);
        if (row.fixed) {
            ImGui::TextColored(palette::FIXED_TEXT, "Fixed");
        } else {
            ImGui::TextColored(palette::DYNAMIC_TEXT, "Dynamic");
        }

        ImGui::PopID();
    }
};
