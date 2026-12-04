#include "shader_catalog.h"

Shader *ShaderCatalog::get(std::string name) {
    return &shaders[name];
}
Shader *ShaderCatalog::add_shader(Shader *shader) {
    shaders.insert({ std::string(shader->name), *shader });
    num_shaders++;
    return shader;
}
Shader *ShaderCatalog::add_shader(const char *name, const char *vertPath, const char *fragPath){
    Shader ret = Shader::create(name, vertPath, fragPath);
    return ShaderCatalog::add_shader(&ret);
}
