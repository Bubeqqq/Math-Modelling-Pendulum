module;

#include <algorithm>

#include <imgui.h>
#include <imgui_internal.h>

export module gui.common.dialog;

import gui.common.palette;
import gui.common.widgets;

constexpr ImVec2 BUTTON_SIZE(120.0f, 0.0f);

export enum class DialogChoice {
    None,
    Confirm,
    Cancel,
};

export namespace dialog {

    void open(const char* id) {
        ImGui::OpenPopup(id);
    }

    bool any_open() {
        return ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);
    }

    bool begin(const char* id) {
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

        ImGui::PushStyleColor(ImGuiCol_ModalWindowDimBg, palette::MODAL_DIM);
        const bool open = ImGui::BeginPopupModal(
            id, nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings
        );
        ImGui::PopStyleColor();

        if (open) {
            // ImGui fades the dim in at a fixed rate; adding the same step again doubles it.
            ImGuiContext& context = *ImGui::GetCurrentContext();
            context.DimBgRatio = std::min(context.DimBgRatio + ImGui::GetIO().DeltaTime * 6.0f, 1.0f);
            ImGui::Spacing();
        }
        return open;
    }

    DialogChoice buttons(const char* confirm_label, const ImVec4 confirm_color, const bool can_confirm = true) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        DialogChoice choice = DialogChoice::None;

        ImGui::BeginDisabled(!can_confirm);
        if (widgets::colored_button(confirm_label, confirm_color, BUTTON_SIZE)) {
            choice = DialogChoice::Confirm;
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        if (ImGui::Button("Cancel", BUTTON_SIZE) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
            choice = DialogChoice::Cancel;
        }

        if (choice != DialogChoice::None) {
            ImGui::CloseCurrentPopup();
        }
        return choice;
    }

    void end() {
        ImGui::EndPopup();
    }

}
