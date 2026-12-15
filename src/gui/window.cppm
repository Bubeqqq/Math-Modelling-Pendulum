module;

#include <stdexcept>

#include <GLFW/glfw3.h>

#include "utils/macros.hpp"

export module gui.window;

import utils.abort;

export class Window {
    PROPERTY(GLFWwindow*, native_handle)

public:
    explicit Window(const int width, const int height, const char* title) {
        assert(glfwInit(), "Failed to initialize GLFW");

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

        native_handle_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
        if (!native_handle_) {
            glfwTerminate();
            panic("Failed to create GLFW window");
        }

        glfwMakeContextCurrent(native_handle_);
        glfwSwapInterval(1);
    }

    void begin_frame() const {
        glfwPollEvents();
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(native_handle_, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    [[nodiscard]]
    bool should_close() const {
        return glfwWindowShouldClose(native_handle_);
    }

    void end_frame() const {
        glfwSwapBuffers(native_handle_);
    }

    ~Window() {
        if (native_handle_) {
            glfwDestroyWindow(native_handle_);
        }
        glfwTerminate();
    }

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};
