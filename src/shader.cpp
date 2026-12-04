#include <fstream>
#include <sstream>

#include "shader.h"
#include "glad/gl.h"
#include "log.h"
#include "state.h"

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

GLuint _createShader(const char *path, GLenum type) {
    std::string str_src = _readFile2String(path);
    const char *src = str_src.c_str();
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        GLint maxLength = 0;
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

bool create_shader(const char *vertPath, const char *fragPath) {
    GLuint vertex_shader = _createShader(vertPath, GL_VERTEX_SHADER);
    if(!vertex_shader)
        return false;
    GLuint fragment_shader = _createShader(fragPath, GL_FRAGMENT_SHADER);
    if(!fragment_shader)
        return false;

    GLuint program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    glDetachShader(program, vertex_shader);
    glDetachShader(program, fragment_shader);

    win_state.activeWindow->shaders[win_state.activeWindow->num_shdrs++] = {
        .ProgramID = program,
    };

    return true;
}

bool Shader::use() {
    if(this->ProgramID == 0) {
        LOG_ERR("Shader Program ID is 0");
        return false;
    }
    // @Correctness: This will always bind textures to unit 0,
    // as such it cannot account for multiple textures in a shader
    if(this->texture)
        glBindTextureUnit(0, this->texture->id);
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
