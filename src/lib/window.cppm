module;

#include <cmath>

#include <GLFW/glfw3.h>

#include "utils/macros.hpp"

export module lib.window;

import lib.glfw_resources;
import utils.pin;
import utils.process;

export struct WindowSettings final {
    const char* title;
    int width;
    int height;
    int min_width;
    int min_height;
    double min_aspect_ratio;
    double max_aspect_ratio;
};

export class Window final : public PinObject {
    PROPERTY(GLFWwindow*, native_handle)

    const WindowSettings settings_;

    int windowed_x_ = 0;
    int windowed_y_ = 0;
    int windowed_width_ = 0;
    int windowed_height_ = 0;
    bool windowed_maximized_ = false;

public:
    explicit Window(const WindowSettings& settings)
        : settings_(settings) {
        glfw_resources::acquire();

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

        native_handle_ = glfwCreateWindow(settings_.width, settings_.height, settings_.title, nullptr, nullptr);
        if (!native_handle_) {
            glfw_resources::release();
            process::panic("Failed to create GLFW window.");
        }

        glfwSetWindowSizeLimits(native_handle_, settings_.min_width, settings_.min_height, GLFW_DONT_CARE, GLFW_DONT_CARE);
        glfwSetWindowUserPointer(native_handle_, this);
        glfwSetWindowSizeCallback(native_handle_, keep_aspect_ratio_in_range);

        glfwMakeContextCurrent(native_handle_);
        glfwSwapInterval(1);
    }

    void begin_frame() const {
        glfwPollEvents();
        glfwMakeContextCurrent(native_handle_);
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(native_handle_, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void maximize() const {
        glfwMaximizeWindow(native_handle_);
    }

    GET bool is_fullscreen() const {
        return glfwGetWindowMonitor(native_handle_) != nullptr;
    }

    void set_fullscreen(const bool fullscreen) {
        if (fullscreen == is_fullscreen()) return;

        if (!fullscreen) {
            glfwSetWindowMonitor(
                native_handle_, nullptr, windowed_x_, windowed_y_, windowed_width_, windowed_height_, GLFW_DONT_CARE
            );
            if (windowed_maximized_) {
                maximize();
            }
            return;
        }

        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        if (!monitor) return;

        windowed_maximized_ = glfwGetWindowAttrib(native_handle_, GLFW_MAXIMIZED) == GLFW_TRUE;
        glfwGetWindowPos(native_handle_, &windowed_x_, &windowed_y_);
        glfwGetWindowSize(native_handle_, &windowed_width_, &windowed_height_);
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        glfwSetWindowMonitor(native_handle_, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    }

    GET bool should_close() const {
        return glfwWindowShouldClose(native_handle_);
    }

    void end_frame() const {
        glfwSwapBuffers(native_handle_);
    }

    ~Window() override {
        glfwSetWindowUserPointer(native_handle_, nullptr);
        glfwDestroyWindow(native_handle_);
        glfw_resources::release();
    }

private:
    static void keep_aspect_ratio_in_range(GLFWwindow* handle, const int width, const int height) {
        const auto* window = static_cast<const Window*>(glfwGetWindowUserPointer(handle));
        const bool resized_by_system = glfwGetWindowMonitor(handle) || glfwGetWindowAttrib(handle, GLFW_MAXIMIZED);
        if (!window || resized_by_system || height <= 0) return;

        const double min_ratio = window->settings_.min_aspect_ratio;
        const double max_ratio = window->settings_.max_aspect_ratio;
        const double ratio = static_cast<double>(width) / height;

        if (ratio > max_ratio) {
            glfwSetWindowSize(handle, width, static_cast<int>(std::ceil(width / max_ratio)));
        } else if (ratio < min_ratio) {
            glfwSetWindowSize(handle, static_cast<int>(std::ceil(height * min_ratio)), height);
        }
    }
};
