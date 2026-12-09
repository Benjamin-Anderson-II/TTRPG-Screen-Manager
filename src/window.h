#pragma once

#include <SDL3/SDL_video.h>

#include "types.h"
#include "rectangle.h"
#include "shader.h"
#include "texture.h"

#define WIN_DEFAULT_WIDTH  800
#define WIN_DEFAULT_HEIGHT 600

struct Window {
    static const u8 max_rects   = 16;
    static const u8 max_buttons = 16;

    char           name[256];
    Rect           rectangles[max_rects];
    Rect           buttons[max_buttons];
    bool (*btn_onClicks[max_buttons])(void);
    ShaderCatalog  shader_catalog;
    TextureCatalog texture_catalog;

    SDL_Window    *window; // u32
    SDL_GLContext context; // u32
    u32  rects_vao = 0;
    u16  num_txtrs = 0;
    u16  num_shdrs = 0;
    u16  width, height;
    u8  num_rects = 0;
    u8  num_buttons = 0;
    bool mouseDown;

    Rect *add_rect(u32 x, u32 y, u32 w, u32 h, Shader *shader);
    bool add_button(u32 x, u32 y, u32 w, u32 h, bool (*on_click)(void));
};

bool create_PCWin();
bool create_GMWin();

void render_window(Window *);

void destroy_window(Window *);
