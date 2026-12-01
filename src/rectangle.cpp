#include "rectangle.h"
#include "glad/gl.h"
#include <string>
#include <sstream>
#include <fstream>
#include "log.h"

#include "state.h"

std::string _readFile2String(std::string fname) {
    std::ifstream file(fname);
    if(!file.is_open()){
        LOG_ERR("Failed to load shader file: {}", fname);
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();
    file.close();

    return ss.str();
}

bool create_rect() {
    Window1 *activeWin = win_state.activeWindow;
    GLuint vao = activeWin->rects_vao;
    GLuint vbo;
    GLuint bindingIdx = 0; // TODO: change this
    glCreateBuffers(1, &vbo);
    float vertices[16] = {
        -1, -1,  0,  0,
         1, -1,  1,  0,
        -1,  1,  0,  1,
         1,  1,  1,  1,
    };
    // bind vbo to vao
    glNamedBufferStorage(vbo, sizeof(vertices), vertices, 0);
    glVertexArrayVertexBuffer(vao, bindingIdx, vbo, 0, 4*sizeof(float));
    glVertexArrayBindingDivisor(vao, bindingIdx, 0);

    // enable vertex indicies
    glVertexArrayAttribBinding(vao, 0, bindingIdx);
    glVertexArrayAttribFormat(vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
    glEnableVertexArrayAttrib(vao, 0);

    // enable texture indicies
    glVertexArrayAttribBinding(vao, 1, bindingIdx);
    glVertexArrayAttribFormat(vao, 1, 2, GL_FLOAT, GL_TRUE, 2*sizeof(float));
    glEnableVertexArrayAttrib(vao, 1);

    activeWin->rectangles[activeWin->num_rects++] = {
        .vbo = vbo,
        .bind_idx = bindingIdx,
        .x = 0, .y = 0,
        .w = 2, .h = 2,
    };

    return true;
}

bool draw_rect(Rectangle1 *rect) {
    if(rect->shader)
        glUseProgram(rect->shader->ProgramID);
    glBindBuffer(GL_ARRAY_BUFFER, rect->vbo);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    return true;
}

void bind_shader_to_rect(Rectangle1 *rect, Shader1 *shader) {
    rect->shader = shader;
}
