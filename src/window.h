#pragma once

#include <SDL3/SDL_video.h>

#include "types.h"
#include "rectangle.h"
#include "shader.h"
#include "texture.h"

#define WIN_DEFAULT_WIDTH  800
#define WIN_DEFAULT_HEIGHT 600

/* Part of a globals and side-effects accepting refactor */
// Should help to reduce the number of instructions in
// initialization and reduce overall headache/technical debt
// later when I innevitably want to change something about
// the structure of the Window object.

struct Window {
    char           name[256];
    Rect           rectangles[256];
    ShaderCatalog  shader_catalog;
    TextureCatalog texture_catalog;

    SDL_Window    *window; // u32
    SDL_GLContext context; // u32
    u32  rects_vao = 0;
    u32  num_shdrs = 0;
    u32  num_rects = 0;
    u32  num_txtrs = 0;
    u32  width, height;
    bool mouseDown;

    Rect *add_rect(u32 x, u32 y, u32 w, u32 h, Shader *shader);
    // bool add_button(f32 x, f32 y, f32 w, f32 h);
};

bool create_PCWin();
bool create_GMWin();

void render_window(Window *);

void destroy_window(Window *);
