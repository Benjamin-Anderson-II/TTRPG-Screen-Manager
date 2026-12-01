#include "callbacks.h"
#include "glad/gl.h"
#include "log.h"
#include "state.h"

void GLFWErrorCallback(int err, const char *desc) {
    LOG_ERR("{}: {}", err, desc);
}

void GLFWKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        win_state.shouldClose = true;
    }
}

void GLDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userProgram){
    LOG_NOTE("OpenGL Debug Message:\n -- {}", message);
}

void GLFWFrameBufferSizeCallback(GLFWwindow *window, int width, int height) {
    if(window == win_state.PCWin.window)
        activate_window(&win_state.PCWin);
    else
        activate_window(&win_state.GMWin);
    glViewport(0, 0, width, height);
}
