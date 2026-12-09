#include "texture.h"

#include <glad/gl.h>

#include <string.h>
#include <stb_image.h>
#include "log.h"

Texture Texture::create(const char name[Texture::name_size], const char *path) {
    u32 texture;
    glCreateTextures(GL_TEXTURE_2D, 1, &texture);
    glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_REPEAT);

    int width, height, numChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(path, &width, &height, &numChannels, 0);
    if(data){
        GLenum dataFormat, internalFormat;
        switch(numChannels) {
            case 4:
                dataFormat = GL_RGBA;
                internalFormat = GL_RGBA8;
            break;
            case 3:
                dataFormat = GL_RGB;
                internalFormat = GL_RGB8;
            break;
            default:
                LOG_ERR("Texture has too few color channels: {}", numChannels);
                return {};
            break;
        }
        glTextureStorage2D(texture, 1, internalFormat, width, height);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTextureSubImage2D(texture, 0, 0, 0, width, height, dataFormat, GL_UNSIGNED_BYTE, data);
        glBindTextureUnit(0, texture);
    } else {
        LOG_ERR("Failed to load texture: {}", path);
        return {};
    }
    stbi_image_free(data);
    LOG_NOTE("NEW TEXTURE: id {}", texture);
    Texture ret = {
        .id = texture,
    };
    memcpy(ret.name, name, Texture::name_size);
    return ret;
}

Texture *TextureCatalog::get(std::string name) {
    return &textures[name];
}
bool TextureCatalog::add_texture(Texture *texture) {
    textures.insert({ std::string(texture->name), *texture });
    num_textures++;
    return true;
}
bool TextureCatalog::add_texture(const char name[Texture::name_size], const char *path){
    textures.insert({std::string(name), Texture::create(name, path)});
    num_textures++;
    return true;
}
