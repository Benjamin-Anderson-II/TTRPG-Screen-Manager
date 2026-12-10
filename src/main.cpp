// Making sure everything is set up for other files
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_init.h>

#include "log.h"
#include "state.h"
#include "window.h"
#include "callbacks.h"
#include "log.h"
#include "input.h"

#define GM_ONLY

std::ofstream logFile;
ContextManager ctx_mngr;


bool init(){
    // Log File Stuff
    logFile.open(LOG_FILE_PATH);
    if(!logFile.is_open()){
        std::cerr << "Fatal Error: Unable to open log file" << std::endl;
        return false;
    }
    LOG_NOTE("Log File Opened");

    SDL_SetLogOutputFunction(SDL_ErrorCallback, nullptr);
    LOG_NOTE("Set SDL Error Callback");

    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)){
        LOG_FATAL("Failed to initialize SDL");
        return false;
    }

    // Create Windows
    init_state();
    // init_GMWin();
    // #ifndef GM_ONLY
    // create_PCWin();
    // #endif

    LOG_NOTE("OpenGL Version: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));

    return true;
}

void destroy() {
    destroy_window(&ctx_mngr.PCWin);
    #ifndef PC_ONLY
    destroy_window(&ctx_mngr.GMWin);
    #endif
    SDL_Quit();
    LOG_NOTE("SDL Terminated");
    if(logFile.is_open())
        logFile.close();
}

int main(int argc, const char *argv[]) {
    printf("Starting Application\n");
    init();

    do {
        render_window(&ctx_mngr.PCWin);
        #ifndef PC_ONLY
        render_window(&ctx_mngr.GMWin);
        #endif
        pollEvents();
    } while(!ctx_mngr.shouldClose);

    destroy();
    return 0;
}
