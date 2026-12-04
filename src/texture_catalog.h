#pragma once
#include <string>
#include <map>
#include "types.h"
#include "texture.h"

struct TextureCatalog {
    std::map<std::string, Texture> textures;
    u32 num_textures = 0;

    Texture *get(std::string texture_name);
    Texture *add_texture(Texture *texture);
    Texture *add_texture(const char name[Texture::name_size], const char *path);
};

