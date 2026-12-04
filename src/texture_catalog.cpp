#include "texture_catalog.h"

Texture *TextureCatalog::get(std::string name) {
    return &textures[name];
}
Texture *TextureCatalog::add_texture(Texture *texture) {
    textures.insert({ std::string(texture->name), *texture });
    num_textures++;
    return texture;
}
Texture *TextureCatalog::add_texture(const char name[Texture::name_size], const char *path){
    Texture ret = Texture::create(name, path);
    return TextureCatalog::add_texture(&ret);
}

