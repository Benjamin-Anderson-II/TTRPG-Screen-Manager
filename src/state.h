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
    glfwMakeContextCurrent(win->window);
    win_state.activeWindow = win;
}
