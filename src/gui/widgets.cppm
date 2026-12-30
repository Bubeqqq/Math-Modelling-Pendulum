module;

#include <imgui.h>

export module gui.widgets;

export namespace widgets {

    void section(const char* title) {
        ImGui::Spacing();
        ImGui::TextDisabled("%s", title);
        ImGui::Separator();
        ImGui::Spacing();
    }

    bool drag_double(
        const char* label,
        double& value,
        const float speed,
        const double min,
        const double max,
        const char* format
    ) {
        ImGui::TextUnformatted(label);
        ImGui::PushID(label);
        ImGui::SetNextItemWidth(-1.0f);
        const bool changed = ImGui::DragScalar(
            "##value", ImGuiDataType_Double, &value, speed, &min, &max, format, ImGuiSliderFlags_AlwaysClamp
        );
        ImGui::PopID();
        return changed;
    }

    bool colored_button(const char* label, const ImVec4 color, const ImVec2 size) {
        const auto shade = [color](const float factor) {
            return ImVec4(color.x * factor, color.y * factor, color.z * factor, color.w);
        };

        ImGui::PushStyleColor(ImGuiCol_Button, color);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, shade(1.15f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, shade(0.85f));
        const bool pressed = ImGui::Button(label, size);
        ImGui::PopStyleColor(3);
        return pressed;
    }

    float half_width() {
        return (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
    }

}
