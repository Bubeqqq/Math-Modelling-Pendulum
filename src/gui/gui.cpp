#include "gui/gui.hpp"

#include <array>
#include <cmath>
#include <cstdio>

#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

namespace gui {
namespace {

// Placeholder state: every field only demonstrates a widget type.
struct State {
    // Inputs
    char name[64] = "Pendulum 1";
    float length = 1.0f;
    float mass = 0.5f;
    int steps = 1000;
    float gravity = 9.81f;
    float angle = 0.8f;
    float damping = 0.1f;
    bool show_trail = true;
    bool show_grid = true;
    int method = 0;                 // radio
    int integrator = 0;             // combo
    int selected_preset = 0;        // list box
    float color[3] = {0.9f, 0.3f, 0.2f};

    // Simulation
    bool running = false;
    float progress = 0.0f;
    float time = 0.0f;
    int click_count = 0;
    bool show_demo = false;

    // Plot data
    std::array<float, 200> samples{};
};

constexpr const char* kIntegrators[] = {"Euler", "Runge-Kutta 4", "Verlet"};
constexpr const char* kPresets[] = {"Small angle", "Large angle", "Heavy damping", "Chaotic"};

void draw_menu_bar(State& s, bool& quit) {
    if (!ImGui::BeginMainMenuBar()) return;
    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New")) {}
        if (ImGui::MenuItem("Open...", "Ctrl+O")) {}
        if (ImGui::MenuItem("Save", "Ctrl+S")) {}
        ImGui::Separator();
        if (ImGui::MenuItem("Quit", "Alt+F4")) quit = true;
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Grid", nullptr, &s.show_grid);
        ImGui::MenuItem("Trail", nullptr, &s.show_trail);
        ImGui::MenuItem("ImGui demo", nullptr, &s.show_demo);
        ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
}

void draw_parameters_tab(State& s) {
    ImGui::InputText("Name", s.name, sizeof(s.name));
    ImGui::InputFloat("Length [m]", &s.length, 0.1f, 1.0f, "%.2f");
    ImGui::InputFloat("Mass [kg]", &s.mass, 0.1f, 1.0f, "%.2f");
    ImGui::InputInt("Steps", &s.steps, 100, 1000);
    ImGui::DragFloat("Gravity [m/s^2]", &s.gravity, 0.05f, 0.0f, 30.0f);
    ImGui::SliderFloat("Initial angle [rad]", &s.angle, -3.14f, 3.14f);
    ImGui::SliderFloat("Damping", &s.damping, 0.0f, 1.0f);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("0 = no friction");

    ImGui::SeparatorText("Method");
    ImGui::RadioButton("Linear", &s.method, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Nonlinear", &s.method, 1);
    ImGui::Combo("Integrator", &s.integrator, kIntegrators, IM_ARRAYSIZE(kIntegrators));

    ImGui::SeparatorText("Appearance");
    ImGui::Checkbox("Show trail", &s.show_trail);
    ImGui::SameLine();
    ImGui::Checkbox("Show grid", &s.show_grid);
    ImGui::ColorEdit3("Bob color", s.color);

    ImGui::SeparatorText("Presets");
    ImGui::ListBox("##presets", &s.selected_preset, kPresets, IM_ARRAYSIZE(kPresets), 4);
    if (ImGui::Button("Load preset")) {
        s.click_count++;
        s.angle = 0.2f + 0.8f * static_cast<float>(s.selected_preset);
    }
}

void draw_results_tab(State& s) {
    ImGui::ProgressBar(s.progress, ImVec2(-FLT_MIN, 0.0f));
    ImGui::Text("t = %.2f s", s.time);

    ImGui::PlotLines("Angle(t)", s.samples.data(), static_cast<int>(s.samples.size()), 0, nullptr,
                     -1.5f, 1.5f, ImVec2(0, 100));

    if (ImGui::BeginTable("results", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Quantity");
        ImGui::TableSetupColumn("Value");
        ImGui::TableSetupColumn("Unit");
        ImGui::TableHeadersRow();
        const struct { const char* name; float value; const char* unit; } rows[] = {
            {"Period", 2.0f, "s"}, {"Max speed", 1.4f, "m/s"}, {"Energy", 0.8f, "J"}};
        for (const auto& r : rows) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::TextUnformatted(r.name);
            ImGui::TableNextColumn(); ImGui::Text("%.2f", r.value);
            ImGui::TableNextColumn(); ImGui::TextUnformatted(r.unit);
        }
        ImGui::EndTable();
    }
}

void draw_controls(State& s) {
    ImGui::Begin("Controls");

    if (ImGui::Button(s.running ? "Pause" : "Start")) s.running = !s.running;
    ImGui::SameLine();
    if (ImGui::Button("Reset")) {
        s.running = false;
        s.progress = 0.0f;
        s.time = 0.0f;
        s.samples.fill(0.0f);
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(placeholder)");

    if (ImGui::BeginTabBar("tabs")) {
        if (ImGui::BeginTabItem("Parameters")) {
            draw_parameters_tab(s);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Results")) {
            draw_results_tab(s);
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("About")) {
            ImGui::TextWrapped("Placeholder GUI for the pendulum simulation. "
                               "Replace the widgets with real controls.");
            ImGui::BulletText("Dear ImGui %s", IMGUI_VERSION);
            ImGui::BulletText("Preset button clicks: %d", s.click_count);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}

void draw_canvas(const State& s) {
    ImGui::Begin("Canvas");
    ImVec2 p0 = ImGui::GetCursorScreenPos();
    ImVec2 size = ImGui::GetContentRegionAvail();
    if (size.x < 50.0f) size.x = 50.0f;
    if (size.y < 50.0f) size.y = 50.0f;
    ImVec2 p1{p0.x + size.x, p0.y + size.y};

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p0, p1, IM_COL32(25, 25, 30, 255));
    dl->PushClipRect(p0, p1, true);

    if (s.show_grid) {
        for (float x = p0.x; x < p1.x; x += 40.0f)
            dl->AddLine({x, p0.y}, {x, p1.y}, IM_COL32(255, 255, 255, 20));
        for (float y = p0.y; y < p1.y; y += 40.0f)
            dl->AddLine({p0.x, y}, {p1.x, y}, IM_COL32(255, 255, 255, 20));
    }

    const float scale = 150.0f;
    const float theta = s.angle * std::cos(s.time * std::sqrt(s.gravity / s.length));
    ImVec2 pivot{p0.x + size.x * 0.5f, p0.y + 40.0f};
    ImVec2 bob{pivot.x + s.length * scale * std::sin(theta),
               pivot.y + s.length * scale * std::cos(theta)};

    if (s.show_trail) dl->AddCircle(pivot, s.length * scale, IM_COL32(255, 255, 255, 40), 64);
    dl->AddLine(pivot, bob, IM_COL32(200, 200, 200, 255), 2.0f);
    dl->AddCircleFilled(pivot, 5.0f, IM_COL32_WHITE);
    dl->AddCircleFilled(bob, 10.0f + 20.0f * s.mass,
                        ImGui::ColorConvertFloat4ToU32({s.color[0], s.color[1], s.color[2], 1.0f}));

    dl->PopClipRect();
    ImGui::InvisibleButton("canvas", size);
    if (ImGui::IsItemHovered()) {
        ImVec2 m = ImGui::GetMousePos();
        ImGui::SetTooltip("x=%.0f y=%.0f", m.x - p0.x, m.y - p0.y);
    }
    ImGui::End();
}

void update(State& s, float dt) {
    if (!s.running) return;
    s.time += dt;
    s.progress = std::fmod(s.progress + dt / 10.0f, 1.0f);
    for (std::size_t i = 0; i + 1 < s.samples.size(); ++i) s.samples[i] = s.samples[i + 1];
    s.samples.back() = s.angle * std::cos(s.time * std::sqrt(s.gravity / s.length));
}

}  // namespace

int run() {
    if (!glfwInit()) {
        std::fprintf(stderr, "Failed to initialize GLFW\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1100, 700, "Pendulum", nullptr, nullptr);
    if (!window) {
        std::fprintf(stderr, "Failed to create window\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    State state;
    bool quit = false;

    while (!glfwWindowShouldClose(window) && !quit) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        update(state, ImGui::GetIO().DeltaTime);
        draw_menu_bar(state, quit);
        draw_controls(state);
        draw_canvas(state);
        if (state.show_demo) ImGui::ShowDemoWindow(&state.show_demo);

        ImGui::Render();
        int w = 0, h = 0;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

}  // namespace gui
