module;

#include <format>
#include <string>

#include <imgui.h>

export module gui.panels.rods_table;

import gui.common.widgets;
import utils.pin;
import viewmodel.panels.element_lists;

constexpr float TABLE_HEIGHT = 180.0f;

export class RodsTable final : public PinObject {
    ElementListsViewModel& lists_;

public:
    explicit RodsTable(ElementListsViewModel& lists)
        : lists_(lists) {}

    void render() {
        widgets::section("RODS");

        constexpr ImGuiTableFlags table_flags =
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersOuter |
            ImGuiTableFlags_BordersInnerV |
            ImGuiTableFlags_ScrollY;

        if (!ImGui::BeginTable("##RodsTable", 4, table_flags, ImVec2(-1.0f, TABLE_HEIGHT))) return;

        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 42.0f);
        ImGui::TableSetupColumn("From", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("To", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Length", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();

        for (const RodRow& row : lists_.rod_rows()) {
            render_row(row);
        }

        ImGui::EndTable();
    }

private:
    void render_row(const RodRow& row) {
        ImGui::TableNextRow();
        ImGui::PushID(static_cast<int>(row.idx));

        ImGui::TableSetColumnIndex(0);
        const std::string label = std::format("#{}", row.idx);
        if (ImGui::Selectable(label.c_str(), row.selected, ImGuiSelectableFlags_SpanAllColumns)) {
            lists_.select_rod(row.idx);
        }

        ImGui::TableSetColumnIndex(1);
        ImGui::TextUnformatted(std::format("#{}", row.p1_idx).c_str());

        ImGui::TableSetColumnIndex(2);
        ImGui::TextUnformatted(std::format("#{}", row.p2_idx).c_str());

        ImGui::TableSetColumnIndex(3);
        ImGui::Text("%.3f m", row.length);

        ImGui::PopID();
    }
};
