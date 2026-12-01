#pragma once

#include <glad/gl.h>

struct Shader {
    GLuint ProgramID;
    // name: string;
};

bool create_shader(const char *vertPath, const char *fragPath);
