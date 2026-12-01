#include "window.h"
#include "callbacks.h"
#include "log.h"
#include "rectangle.h"
#include "state.h"
#include "texture.h"

#include "GLFW/glfw3.h"
#include <glad/gl.h>
#include <stb_image.h>

#include <cstring>

bool _createWin(Window *win, const char winName[256]) {
    memcpy(win->name, winName, 256);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
    // glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    win->window = glfwCreateWindow(WIN_DEFAULT_WIDTH, WIN_DEFAULT_HEIGHT, winName, nullptr, nullptr);
    if(!win->window){
        LOG_ERR("Failed to create window");
        glfwTerminate();
        return false;
    }

    glfwSetKeyCallback(win->window, GLFWKeyCallback);
    glfwSetFramebufferSizeCallback(win->window, GLFWFrameBufferSizeCallback);

    glfwMakeContextCurrent(win->window);
    auto version = gladLoadGL(glfwGetProcAddress);
    if(!version){
        glfwTerminate();
        return false;
    }
    glfwSwapInterval(1);

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(GLDebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE,             0, nullptr, GL_FALSE);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_MEDIUM, 0, nullptr, GL_TRUE);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_HIGH,   0, nullptr, GL_TRUE);

    // TODO: Create State structure
    // State state = State::create();

    glCreateVertexArrays(1, &win->rects_vao);
    glBindVertexArray(win->rects_vao);
    GLuint ebo;
    GLuint indicies[6] = { 0,1,2, 3,2,1 };
    glCreateBuffers(1, &ebo);
    glNamedBufferStorage(ebo, sizeof(indicies), indicies, 0);
    glVertexArrayElementBuffer(win->rects_vao, ebo);

    glDrawBuffer(GL_BACK);
    glClearColor(1,0,0,1);

    create_rect();

    return true;
}

bool create_PCWin() {
    win_state.activeWindow = &win_state.PCWin;
    _createWin(&win_state.PCWin, "Player");
    if(win_state.PCWin.window == 0)
        return false;
    create_shader("src/shaders/player_vertex.glsl", "src/shaders/player_fragment.glsl");
    bind_shader_to_rect(&win_state.PCWin.rectangles[0], &win_state.PCWin.shaders[0]);
    create_texture("textures/container.jpg");
    create_rect(.25, .25, .5, .5);
    create_shader("src/shaders/rectangle_default_vertex.glsl", "src/shaders/rectangle_default_fragment.glsl");
    bind_shader_to_rect(&win_state.PCWin.rectangles[1], &win_state.PCWin.shaders[1]);
    return true;
}
bool create_GMWin() {
    win_state.activeWindow = &win_state.GMWin;
    _createWin(&win_state.GMWin, "Game Master");
    if(win_state.GMWin.window == 0)
        return false;
    create_shader("src/shaders/rectangle_default_vertex.glsl", "src/shaders/rectangle_default_fragment.glsl");
    bind_shader_to_rect(&win_state.GMWin.rectangles[0], &win_state.GMWin.shaders[0]);
    return true;
}

void render_window(Window *win) {
    if(win_state.activeWindow != win)
        activate_window(win);
    glClear(GL_COLOR_BUFFER_BIT);
    for(int i = 0; i < win->num_rects; i++) {
        draw_rect(win->rectangles+i);
    }
    glfwSwapBuffers(win->window);
}

void destroy_window(Window *win) {
    if(win->window)
        glfwDestroyWindow(win->window);
    if(win->rects_vao)
        glDeleteVertexArrays(1, &win->rects_vao);
}
