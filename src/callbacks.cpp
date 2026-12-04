#include "callbacks.h"
#include "glad/gl.h"
#include "log.h"
#include <SDL_log.h>

void SDL_ErrorCallback(void *userdata, int category, SDL_LogPriority prio, const char* msg) {
    if(prio == SDL_LOG_PRIORITY_ERROR || prio == SDL_LOG_PRIORITY_CRITICAL)
        LOG_ERR("{}", msg);
}

void GL_DebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userProgram){
    LOG_NOTE("OpenGL Debug Message:\n -- {}", message);
}
