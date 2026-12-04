#pragma once

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <SDL3/SDL_video.h>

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

struct Window {
    SDL_Window   *window;
    SDL_GLContext context;
    char name[256];
    GLuint rects_vao;
    // Start 'em off at 256, if I find that it needs to be
    // dynamic later, then I can make it dynamic later
    unsigned int num_rects;
    Rectangle rectangles[256];
    unsigned int num_shdrs;
    Shader shaders[256];
    unsigned int num_txtrs;
    Texture textures[256];
};

bool create_PCWin();
bool create_GMWin();

void render_window(Window *);

void destroy_window(Window *);
