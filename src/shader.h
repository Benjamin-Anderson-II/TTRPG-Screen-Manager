#pragma once

#include <map>
#include <string>
#include "texture.h"

struct Shader {
    static const u8 name_size = 64;
    char name[name_size];
    u32     ProgramID;

    static Shader create(const char name[name_size], const char *vertPath, const char *fragPath);
    bool use(Texture *tex=nullptr);
};

struct ShaderCatalog {
    std::map<std::string, Shader> shaders;
    u32 num_shaders = 0;

    Shader *get(std::string shader_name);
    bool add_shader(Shader *shader);
    bool add_shader(const char *name, const char *vertPath, const char *fragPath);
};
