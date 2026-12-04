#pragma once
#include <string>
#include <map>
#include "types.h"
#include "shader.h"

struct ShaderCatalog {
    std::map<std::string, Shader> shaders;
    u32 num_shaders = 0;

    Shader *get(std::string shader_name);
    Shader *add_shader(Shader *shader);
    Shader *add_shader(const char *name, const char *vertPath, const char *fragPath);
};
