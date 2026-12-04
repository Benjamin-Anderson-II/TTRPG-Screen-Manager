#include "input.h"
#include "state.h"
#include <SDL_events.h>
#include <SDL_keycode.h>

void pollEvents() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_KEYDOWN) {
            switch(event.key.keysym.sym) {
                case SDLK_ESCAPE:
                win_state.shouldClose = true;
                break;
                default: break;
            }
        } else if(event.type == SDL_QUIT)
            win_state.shouldClose = true;
    }
}
