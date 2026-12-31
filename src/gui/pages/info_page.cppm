module;

#include <imgui.h>

export module gui.pages.info_page;

import gui.common.palette;
import gui.common.widgets;
import gui.pages.controls_info;

constexpr float MAX_TEXT_WIDTH = 760.0f;
constexpr float PAGE_PADDING = 24.0f;

constexpr const char* MODEL_DESCRIPTION = "";

export namespace info_page {

    void render_math_model() {
        const ImVec4 formula_color(0.75f, 0.88f, 1.0f, 1.0f);

        auto section = [](const char* title) {
            ImGui::Spacing();
            ImGui::SeparatorText(title);
        };

        auto formula = [&](const char* text) {
            ImGui::Indent(12.0f);
            ImGui::PushStyleColor(ImGuiCol_Text, formula_color);
            ImGui::TextUnformatted(text);
            ImGui::PopStyleColor();
            ImGui::Unindent(12.0f);
        };

        auto note = [](const char* text) {
            ImGui::TextWrapped("%s", text);
        };

        // Basics
        section("Basics");
        formula("w = 0          (does not move)\n"
                "w = 1 / mass");
        ImGui::Spacing();
        note("(x, y) - where the point is\n"
            "(x_prev, y_prev) - where the point was");

        // 1. Gravity
        section("1. Gravity");
        note("Air resistance:");
        formula("d = e^(-gamma * dt)");

        ImGui::Spacing();
        note("Step length:");
        formula("dx = (x - x_prev) * d\n"
                "dy = (x - y_prev) * d\n"
                "L  = sqrt(dx^2 + dy^2)");

        ImGui::Spacing();
        note("Maximum displacement (dp_max). If L > dp_max:");
        formula("dx = dx * (dp_max / L)\n"
                "dy = dy * (dp_max / L)");

        ImGui::Spacing();
        formula("x_new = x + dx\n"
                "y_new = y + dy + g * dt^2");

        // 2. Constraints  
        section("2. Rod constraints");
        note("Points may have drifted apart. For each rod:");
        formula("dx = x_B - x_A\n"
                "dy = y_B - y_A\n"
                "L  = sqrt(dx^2 + dy^2)\n"
                "L_0 -> correct length\n"
                "Error = L - L_0");

        ImGui::Spacing();
        note("Vector of length 1 and direction from A to B:");
        formula("n_x = dx / L\n"
                "n_y = dy / L");

        ImGui::Spacing();
        formula("u_A = w_A / (w_A + w_B)\n"
                "u_B = w_B / (w_A + w_B)");

        ImGui::Spacing();
        formula("x_A = x_A + u_A * Error * n_x\n"
                "x_B = x_B - u_B * Error * n_x\n"
                "y_A = y_A + u_A * Error * n_y\n"
                "y_B = y_B - u_B * Error * n_y");

        // 3. Moving to the mouse  
        section("3. Moving to the mouse");
        note("We find the grabbed point (x, y)\n"
            "(m_x, m_y) - cursor position\n"
            "alpha - percentage of distance covered per frame");
        formula("s_x = alpha * (m_x - x)\n"
                "s_y = alpha * (m_y - y)");

        ImGui::Spacing();
        note("If sqrt(s_x^2 + s_y^2) > dp_max, shorten as before.");
        formula("x = x + s_x\n"
                "y = y + s_y");

        // 4. Collisions  
        section("4. Collisions (point-point)");
        note("We check every pair of points A, B (r_A, r_B - radii):");
        formula("dx = x_B - x_A\n"
                "dy = y_B - y_A\n"
                "L  = sqrt(dx^2 + dy^2)\n"
                "R_min = r_A + r_B");

        ImGui::Spacing();
        note("Collision occurs when L < R_min:");
        formula("delta = R_min - L\n"
                "u_A = w_A / (w_A + w_B)\n"
                "u_B = w_B / (w_A + w_B)\n"
                "n_x = dx / L\n"
                "n_y = dy / L");

        ImGui::Spacing();
        formula("x_A = x_A - u_A * delta * n_x\n"
                "x_B = x_B + u_B * delta * n_x\n"
                "y_A = y_A - u_A * delta * n_y\n"
                "y_B = y_B + u_B * delta * n_y");

        // 5. Point-segment collision  
        section("5. Point-segment collision");
        note("Ball P, radius r_p\n"
            "Rod connecting A and B, half-thickness r_s");
        formula("u_x = x_B - x_A     v_x = x_P - x_A\n"
                "u_y = y_B - y_A     v_y = y_P - y_A");

        ImGui::Spacing();
        note("Projecting the ball perpendicularly onto the line of the rod (dot product):");
        formula("t_s = (v_x * u_x + v_y * u_y) / (u_x^2 + u_y^2)");

        ImGui::Spacing();
        note("t_s = 0 => at point A\n"
            "t_s = 1 => at point B\n"
            "t < 0 v t > 1 => outside the rod (clamp to [0, 1])");

        ImGui::Spacing();
        formula("q_x = x_A + t * u_x\n"
                "q_y = y_A + t * u_y\n"
                "dx  = x_P - q_x\n"
                "dy  = y_P - q_y\n"
                "L   = sqrt(dx^2 + dy^2)\n"
                "R_min = r_p + r_s");

        ImGui::Spacing();
        note("If L < R_min => delta = R_min - L:");
        formula("n_x = dx / L\n"
                "n_y = dy / L");
        note("If L = 0:");
        formula("n_x = -u_y / sqrt(u_x^2 + u_y^2)\n"
                "n_y =  u_x / sqrt(u_x^2 + u_y^2)");

        ImGui::Spacing();
        formula("W = w_p + (1 - t)^2 * w_A + t^2 * w_B\n"
                "lambda = delta / W");

        ImGui::Spacing();
        formula("x_P = x_P + w_p * lambda * n_x\n"
                "y_P = y_P + w_p * lambda * n_y\n"
                "x_A = x_A - (1 - t) * w_A * lambda * n_x\n"
                "y_A = y_A - (1 - t) * w_A * lambda * n_y\n"
                "x_B = x_B - t * w_B * lambda * n_x\n"
                "y_B = y_B - t * w_B * lambda * n_y");
    }

    void render() {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, palette::SIDEBAR_BACKGROUND);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 6.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(PAGE_PADDING, PAGE_PADDING));

        if (ImGui::BeginChild("##InfoPage", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding)) {
            widgets::section("CONTROLS");
            controls_info::render();

            ImGui::Spacing();
            widgets::section("MATHEMATICAL MODEL");
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + MAX_TEXT_WIDTH);
            render_math_model();
            ImGui::PopTextWrapPos();
        }
        ImGui::EndChild();

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();
    }
}
