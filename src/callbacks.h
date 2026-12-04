#pragma once

#include <SDL3/SDL_log.h>
#include <glad/gl.h>

void SDL_ErrorCallback(void *userdata, int category, SDL_LogPriority prio, const char* msg);

void GL_DebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *message, const void *userProgram);
