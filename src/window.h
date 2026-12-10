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
    Rect           rect_stack[max_rects];
    Rect           button_stack[max_buttons];
    bool (*btn_onClicks[max_buttons])(void);

    SDL_Window    *window; // u32
    SDL_GLContext context; // u32
    u32  id;
    u32  rects_vao = 0;
    u16  width, height;
    u8  num_rects = 0;
    u8  num_buttons = 0;
    bool mouseDown;

    Rect *add_rect(u32 x, u32 y, u32 w, u32 h, Shader *shader);
    bool add_button(u32 x, u32 y, u32 w, u32 h, bool (*on_click)(void));
};

// I have to half-bake the first context so that I can write all of the
// shared info inbetween the creation of the two of them.
bool init_GMWin();
bool init_PCWin(); // init-fill is here for symmetry, technically they should
                   // be one function

// Here's where we give the windows their backgrounds and all of their features.
bool fill_GMWin();
bool fill_PCWin();

void render_window(Window *);

void destroy_window(Window *);
