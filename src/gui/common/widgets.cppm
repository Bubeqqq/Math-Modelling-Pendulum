module;

#include <algorithm>
#include <type_traits>

#include <imgui.h>

export module gui.common.widgets;

import utils.ints;

template <typename T>
constexpr ImGuiDataType data_type() {
    if constexpr (std::is_same_v<T, double>) {
        return ImGuiDataType_Double;
    } else {
        static_assert(std::is_same_v<T, u32>);
        return ImGuiDataType_U32;
    }
}

void help_marker(const char* help) {
    constexpr float tooltip_width_in_chars = 28.0f;

    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * tooltip_width_in_chars);
        ImGui::TextUnformatted(help);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}

template <typename T, typename RenderSlider>
bool slider_with_input(const char* label, const char* help, T& value, const T min, const T max, const char* format, RenderSlider render_slider) {
    ImGui::PushID(label);
    ImGui::BeginGroup();
    ImGui::TextUnformatted(label);
    help_marker(help);

    constexpr float input_width_ratio = 0.36f;
    const float available = ImGui::GetContentRegionAvail().x;
    const float input_width = available * input_width_ratio;

    ImGui::SetNextItemWidth(available - input_width - ImGui::GetStyle().ItemSpacing.x);
    bool changed = render_slider();

    ImGui::SameLine();
    ImGui::SetNextItemWidth(input_width);
    if (ImGui::InputScalar("##input", data_type<T>(), &value, nullptr, nullptr, format)) {
        value = std::clamp(value, min, max);
        changed = true;
    }

    ImGui::EndGroup();
    ImGui::PopID();
    return changed;
}

export namespace widgets {

    template <typename T>
    struct Range final {
        T min;
        T max;
        bool logarithmic = false;
    };

    void section(const char* title) {
        ImGui::Spacing();
        ImGui::TextDisabled("%s", title);
        ImGui::Separator();
        ImGui::Spacing();
    }

    template <typename T>
    bool slider(const char* label, const char* help, T& value, const Range<T>& range, const char* format) {
        return slider_with_input(label, help, value, range.min, range.max, format, [&] {
            ImGuiSliderFlags flags = ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoInput;
            if (range.logarithmic) {
                flags |= ImGuiSliderFlags_Logarithmic;
            }
            return ImGui::SliderScalar("##slider", data_type<T>(), &value, &range.min, &range.max, "", flags);
        });
    }

    bool vec2_input(const char* label, const char* help, double& x, double& y, const char* format) {
        ImGui::PushID(label);
        ImGui::BeginGroup();
        ImGui::TextUnformatted(label);
        help_marker(help);

        const float spacing = ImGui::GetStyle().ItemSpacing.x;
        const float labels_width = ImGui::CalcTextSize("X").x + ImGui::CalcTextSize("Y").x;
        const float field_width = (ImGui::GetContentRegionAvail().x - labels_width - 3.0f * spacing) * 0.5f;

        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("X");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(field_width);
        bool changed = ImGui::InputDouble("##x", &x, 0.0, 0.0, format);

        ImGui::SameLine();
        ImGui::TextUnformatted("Y");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(field_width);
        changed |= ImGui::InputDouble("##y", &y, 0.0, 0.0, format);

        ImGui::EndGroup();
        ImGui::PopID();
        return changed;
    }

    bool checkbox(const char* label, const char* help, bool& value) {
        const bool changed = ImGui::Checkbox(label, &value);
        help_marker(help);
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

    bool begin_side_panel(const char* id, const float width, const ImU32 background) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, background);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
        return ImGui::BeginChild(id, ImVec2(width, 0.0f), ImGuiChildFlags_Borders);
    }

    void end_side_panel() {
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
    }

}
