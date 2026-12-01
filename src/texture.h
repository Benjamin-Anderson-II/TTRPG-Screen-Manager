#pragma once
#include <glad/gl.h>

struct Texture {
    GLuint id;
    // name: string
};

bool create_texture(const char *path);
