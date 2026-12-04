#pragma once

#include "window.h"

struct ContextManager {
    Window PCWin;
    Window GMWin;
    Window *activeWindow;
    bool shouldClose;
};

extern ContextManager win_state;

static inline void activate_window(Window *win) {
    SDL_GL_MakeCurrent(win->window, win->context);
    win_state.activeWindow = win;
}
