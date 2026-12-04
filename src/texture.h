#pragma once
#include <glad/gl.h>

#include "types.h"

struct Texture {
    u32 id;
    // name: string
};

bool create_texture(const char *path);
