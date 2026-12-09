#include "input.h"
#include "state.h"
#include "window.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>

void _keyboardEvents(SDL_KeyboardEvent event) {
    switch(event.key) {
        case SDLK_ESCAPE:
        win_state.shouldClose = true;
        break;
        case SDLK_Q:
        win_state.shouldClose=true;
        break;
        default: break;
    }
}

void _mouse_down(SDL_MouseButtonEvent event) {
    // Window *win = win_state.activeWindow;
    // win->mouseDown = true;
    // win->add_rect(event.x, win->height-event.y, 0, 0, win->shader_catalog.get("window"));
    /* Loop over all buttons and see if we're in range */
    Window *win = win_state.activeWindow;
    for(i8 i = win->num_buttons-1; i >= 0; --i) {
        if(event.x >= win->buttons[i].p0.x && event.x <= win->buttons[i].p1.x &&
           win->height-event.y >= win->buttons[i].p0.y && win->height-event.y <= win->buttons[i].p1.y) {
            win->btn_onClicks[i]();
        }
    }
}
void _mouse_up(SDL_MouseButtonEvent event) {
    // Window *win = win_state.activeWindow;
    // win->mouseDown = false;
    // win->rectangles[win->num_rects-1].destroy();
    // win->num_rects--;
}

void _mouse_move(SDL_MouseMotionEvent event) {
    Window *win = win_state.activeWindow;
    if(win->mouseDown){
        Rect *rect = &win->rectangles[win->num_rects-1];
        // x* =     x/(w/2)-1;
        // y* = (h-y)/(h/2)-1;   The (h-y) is to account for SDL having a different coord system
        float newX = event.x / ((float)win->width  / 2.) - 1;
        float newY = (win->height - event.y) / ((float)win->height / 2.) - 1;
        rect->change_pos(rect->p0, vec2(newX, newY));
    }
}

void pollEvents() {
    SDL_Event event;
    Window *win = win_state.activeWindow;
    while(SDL_PollEvent(&event)) {
        switch(event.type) {
            case SDL_EVENT_KEY_DOWN:
            _keyboardEvents(event.key);
            break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            _mouse_down(event.button);
            break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
            _mouse_up(event.button);
            break;

            case SDL_EVENT_MOUSE_MOTION:
            _mouse_move(event.motion);
            break;

            case SDL_EVENT_QUIT:
            win_state.shouldClose = true;
            break;

            default: break;
        }
    }
}
