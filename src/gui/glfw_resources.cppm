module;

#include <GLFW/glfw3.h>

export module gui.glfw_resources;

import utils.ints;
import utils.process;

// A global resource acquisitor used for GLFW initialization / termination.
// Not thread-safe, but GLFW must only be used from the main thread anyway.

static usize glfw_users = 0;

export namespace glfw_resources {

    void acquire() {
        if (glfw_users == 0) {
            process::assert(glfwInit(), "Failed to initialize GLFW.");
        }
        ++glfw_users;
    }

    void release() {
        if (--glfw_users == 0) {
            glfwTerminate();
        }
    }

}
