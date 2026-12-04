#include "callbacks.h"
#include "glad/gl.h"
#include "log.h"

void SDL_ErrorCallback(void *userdata, i32 category, SDL_LogPriority prio, const char* msg) {
    if(prio == SDL_LOG_PRIORITY_ERROR || prio == SDL_LOG_PRIORITY_CRITICAL)
        LOG_ERR("{}", msg);
}

void GL_DebugCallback(GLenum source, GLenum type, u32 id, GLenum severity,
                      i32 length, const char *message, const void *userProgram) {
    LOG_ERR("OpenGL Debug Message:\n -- {}", message);
}
