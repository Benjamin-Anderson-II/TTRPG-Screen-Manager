#pragma once

#include "shader.h"
#include "texture.h"
#include "window.h"

struct ContextManager {
    Window PCWin;
    Window GMWin;
    TextureCatalog texture_catalog;
    ShaderCatalog  shader_catalog;
    Window *activeWindow;
    u32 rects_ebo;
    u32 background_vbo;
    u16  num_txtrs = 0;
    u16  num_shdrs = 0;
    bool shouldClose;
};

extern ContextManager ctx_mngr;

bool init_state();

static inline void activate_window(Window *win) {
    SDL_GL_MakeCurrent(win->window, win->context);
    ctx_mngr.activeWindow = win;
}
