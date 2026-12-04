#include "input.h"
#include "state.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>

void pollEvents() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_EVENT_KEY_DOWN) {
            switch(event.key.key) {
                case SDLK_ESCAPE:
                win_state.shouldClose = true;
                break;
                default: break;
            }
        } else if(event.type == SDL_EVENT_QUIT)
            win_state.shouldClose = true;
    }
}
