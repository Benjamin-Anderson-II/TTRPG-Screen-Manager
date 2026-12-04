#pragma once
#include <string>
#include <map>
#include "shader.h"

struct ShaderCatalog {
    std::map<std::string, Shader *> shaders;
};
