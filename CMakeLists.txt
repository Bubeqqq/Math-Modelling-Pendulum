cmake_minimum_required(VERSION 3.21)

project(MathModellingPendulum VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# GLFW: window + OpenGL context + input (Windows, Linux X11/Wayland)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.4
  GIT_SHALLOW TRUE
)

# Dear ImGui: buttons, sliders, text, windows, canvas (ImDrawList)
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.91.9b
  GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw imgui)

find_package(OpenGL REQUIRED)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
  ${imgui_SOURCE_DIR}
  ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(imgui PUBLIC glfw OpenGL::GL)

add_executable(pendulum
  src/main.cpp
  src/gui/gui.cpp
)

target_link_libraries(pendulum PRIVATE imgui)

target_include_directories(pendulum PRIVATE src)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(pendulum PRIVATE -Wall -Wextra -Wpedantic)
endif()

# MinGW's libstdc++ keeps the std::print terminal helpers in libstdc++exp.
if(MINGW)
  target_link_libraries(pendulum PRIVATE stdc++exp)
endif()

# Portability: do not depend on the compiler runtime being installed on the target machine.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_link_options(pendulum PRIVATE -static-libgcc -static-libstdc++)
  if(MINGW)
    target_link_options(pendulum PRIVATE -static)  # also embeds winpthread
  endif()
endif()
