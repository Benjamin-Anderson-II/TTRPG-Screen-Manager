#pragma once

#include <map>
#include <string>
#include "texture.h"

//  TODO: Give rectangle the default shader on creation
//          - Additionally, allow different shaders on creation of rect
//          i.e.: create_rect(x, y, w, h, vert="default_vertex", frag="default_frag")
//
// Separate TODO: Move Shaders and Textures out of Contexts
//      - This one's gonna require a bit of reading (which sucks),
//        but should make for less copy-pasting later when I'm using the same data
//        in the GM and PC windows

struct Shader {
    static const u8 name_size = 64;
    char name[name_size];
    u32     ProgramID;
    Texture *texture;

    static Shader create(const char name[name_size], const char *vertPath, const char *fragPath);
    bool use();
    bool bind_texture(Texture *tex);
};

struct ShaderCatalog {
    std::map<std::string, Shader> shaders;
    u32 num_shaders = 0;

    Shader *get(std::string shader_name);
    Shader *add_shader(Shader *shader);
    Shader *add_shader(const char *name, const char *vertPath, const char *fragPath);
};
