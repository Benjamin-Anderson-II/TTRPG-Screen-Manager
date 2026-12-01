#pragma once

#include "window.h"

struct ContextManager {
    Window1 PCWin;
    Window1 GMWin;
    Window1 *activeWindow;
    bool shouldClose;
};

extern ContextManager win_state;

static inline void activate_window(Window1 *win) {
    glfwMakeContextCurrent(win->window);
    win_state.activeWindow = win;
}
