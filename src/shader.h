#pragma once

#include <glad/gl.h>

struct Shader {
    GLuint ProgramID;
    // name: string;
    bool use() { glUseProgram(ProgramID); return true; }
};

bool create_shader(const char *vertPath, const char *fragPath);
