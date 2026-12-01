#include "rectangle.h"
#include "glad/gl.h"
#include <glm/trigonometric.hpp>
#include <string>
#include <sstream>
#include <fstream>
#include "log.h"
#include <glm/gtc/type_ptr.hpp>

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

// params are given on the bounds [0,1], but NDC is [-1,1], 
// so we need to transform them
bool create_rect(float x, float y, float w, float h) {
    // Should just work. I didn't really do the math for it
    glm::mat3 transform = {{ w,   0,   x*2-1 },
                           { 0,   h,   y*2-1 },
                           { 0,   0,   1     }};
    Window *activeWin = win_state.activeWindow;
    GLuint vao = activeWin->rects_vao;
    GLuint vbo;
    GLuint bindingIdx = activeWin->num_rects;
    glCreateBuffers(1, &vbo);
    float vertices[16] = { -1, -1,  0,  0,
                            1, -1,  1,  0,
                           -1,  1,  0,  1,
                            1,  1,  1,  1, };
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

    Rectangle rect = {
        .vbo = vbo,
        .bind_idx = bindingIdx,
        .transform = transform,
        .shader = nullptr,
    };

    activeWin->rectangles[activeWin->num_rects++] = rect;
    LOG_NOTE("Created Rectangle {}: vbo {}", activeWin->num_rects-1, vbo);

    return true;
}

bool draw_rect(Rectangle *rect) {
    if(rect->shader)
        glUseProgram(rect->shader->ProgramID);
    glBindBuffer(GL_ARRAY_BUFFER, rect->vbo);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*4,nullptr);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    return true;
}

void bind_shader_to_rect(Rectangle *rect, Shader *shader) {
    rect->shader = shader;
    glUseProgram(shader->ProgramID);
    GLint loc = glGetUniformLocation(shader->ProgramID, "transMat");
    glUniformMatrix3fv(loc, 1, GL_FALSE, glm::value_ptr(rect->transform));
}
