#pragma once
#include <glad/gl.h>

#include "types.h"

struct Texture {
    static const u8 name_size = 64;
    char name[name_size];
    u32 id;

    static Texture create(const char name[name_size], const char *path);
};

bool create_texture(const char *path);
