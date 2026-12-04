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
    SDL_Window    *window;
    SDL_GLContext context;
    GLuint        rects_vao = 0;
    GLuint        num_shdrs = 0;
    GLuint        num_rects = 0;
    GLuint        num_txtrs = 0;
    GLuint        width, height;
    bool          mouseDown;

    char      name[256];
    Rectangle rectangles[256];
    Shader    shaders[256];
    Texture   textures[256];
};

bool create_PCWin();
bool create_GMWin();

void render_window(Window *);

void destroy_window(Window *);
