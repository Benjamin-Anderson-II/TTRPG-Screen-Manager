#include <glad/gl.h>

#include <fstream>
#include <sstream>
#include <string.h>

#include "shader.h"
#include "log.h"

std::string _readFile2String(const char *fname) {
    std::ifstream file(fname);
    if(!file.is_open()){
        LOG_ERR("Failed to open shader file: {}", fname);
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();
    file.close();

    return ss.str();
}

u32 _createShader(const char *path, GLenum type) {
    std::string str_src = _readFile2String(path);
    const char *src = str_src.c_str();
    u32 shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        i32 maxLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);

        // maxLength includes the null terminator
        std::string errorLog(maxLength, '\0');
        glGetShaderInfoLog(shader, maxLength, &maxLength, &errorLog[0]);

        LOG_ERR("Failed to create {} shader",
                (type == GL_VERTEX_SHADER) ? "Vertex  " : "Fragment");
        if(!maxLength)
            LOG_ERR("-- Info Log Max Length is 0.");
        else
            LOG_ERR("-- {}", errorLog);
        glDeleteShader(shader);
        return 0;
    } else
        LOG_NOTE("{} Shader Compiled Successfully",
                (type==GL_VERTEX_SHADER) ? "Vertex  ": "Fragment");
    return shader;
}

Shader Shader::create(const char name[Shader::name_size], const char *vertPath, const char *fragPath) {
    u32 vertex_shader = _createShader(vertPath, GL_VERTEX_SHADER);
    if(!vertex_shader)
        return {};
    u32 fragment_shader = _createShader(fragPath, GL_FRAGMENT_SHADER);
    if(!fragment_shader)
        return {};

    u32 program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    glDetachShader(program, vertex_shader);
    glDetachShader(program, fragment_shader);

    Shader ret = {
        .ProgramID = program,
        .texture = nullptr,
    };
    memcpy(ret.name, name, Shader::name_size);
    return ret;
}

bool Shader::use() {
    if(this->ProgramID == 0) {
        LOG_ERR("Shader {}: Program ID is 0", this->name);
        return false;
    }
    // @Correctness: This will always bind textures to unit 0,
    // as such it cannot account for multiple textures in a shader
    if(this->texture)
        glBindTextureUnit(0, this->texture->id);
    // LOG_NOTE("Shader {}: Texture: {}", this->name, this->texture->id);
    glUseProgram(this->ProgramID);
    GLenum err = glGetError();
    if(err != GL_NO_ERROR) {
        fprintf(stderr, "ERROR IN SHADER USE: %d\n", err);
    }
    return true;
}

bool Shader::bind_texture(Texture *tex) {
    this->texture = tex;
    return true;
}

/* SHADER CATALOG CODE */

Shader *ShaderCatalog::get(std::string name) {
    return &shaders[name];
}
bool ShaderCatalog::add_shader(Shader *shader) {
    shaders.insert({ std::string(shader->name), *shader });
    num_shaders++;
    return true;
}
bool ShaderCatalog::add_shader(const char *name, const char *vertPath, const char *fragPath){
    shaders.insert({std::string(name), Shader::create(name, vertPath, fragPath)});
    num_shaders++;
    return true;
}
