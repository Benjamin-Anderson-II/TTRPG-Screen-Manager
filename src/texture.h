#pragma once
#include <map>
#include <string>

#include "types.h"

struct Texture {
    static const u8 name_size = 64;
    char name[name_size];
    u32 id;

    static Texture create(const char name[name_size], const char *path);
};

struct TextureCatalog {
    std::map<std::string, Texture> textures;
    u32 num_textures = 0;

    Texture *get(std::string texture_name);
    Texture *add_texture(Texture *texture);
    Texture *add_texture(const char name[Texture::name_size], const char *path);
};
