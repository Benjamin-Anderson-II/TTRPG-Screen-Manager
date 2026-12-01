#pragma once

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "shader.h"
#include "rectangle.h"
#include "texture.h"

#define WIN_DEFAULT_WIDTH  800
#define WIN_DEFAULT_HEIGHT 600

/* Part of a globals and side-effects accepting refactor */
// Should help to reduce the number of instructions in
// initialization and reduce overall headache/technical debt
// later when I innevitably want to change something about
// the structure of the Window object.

struct Window1 {
    GLFWwindow *window;
    char name[256];
    GLuint rects_vao;
    // Start 'em off at 256, if I find that it needs to be
    // dynamic later, then I can make it dynamic later
    unsigned int num_rects;
    Rectangle1 rectangles[256];
    unsigned int num_shdrs;
    Shader1 shaders[256];
    unsigned int num_txtrs;
    Texture textures[256];
    // std::vector<Rectangle1*> rectangles;
    // std::vector<Shader1*> shaders;
};

bool create_PCWin();
bool create_GMWin();

void render_window(Window1 *);

void destroy_window(Window1 *);
