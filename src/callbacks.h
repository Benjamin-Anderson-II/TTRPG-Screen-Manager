#pragma once

#include <SDL3/SDL_log.h>
#include <glad/gl.h>

#include "types.h"

void SDL_ErrorCallback(void *userdata, i32 category, SDL_LogPriority prio, const char* msg);

void GL_DebugCallback(GLenum source, GLenum type, u32 id, GLenum severity, i32 length, const GLchar *message, const void *userProgram);
