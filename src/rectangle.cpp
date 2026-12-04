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
Rectangle Rectangle::create(float x, float y, float w, float h) {
    x = x*2-1;
    y = y*2-1;
    w *= 2;
    h *= 2;
    Window *activeWin = win_state.activeWindow;
    GLuint vao = activeWin->rects_vao;
    GLuint vbo;
    // @Correctness: if a rectangle is removed from the array, the num_rects
    // value will decrement. Then, the next rectangle to be created will overwrite
    // the last one in the array
    GLuint bindingIdx = activeWin->num_rects;
    glm::vec2 p0 = {x, y};
    glm::vec2 p1 = {x+w, y+h};
    glCreateBuffers(1, &vbo);
    float vertices[16] = { p0.x,  p0.y,  0,  0,
                           p1.x,  p0.y,  1,  0,
                           p0.x,  p1.y,  0,  1,
                           p1.x,  p1.y,  1,  1, };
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

    LOG_NOTE("NEW RECTANGLE: vbo {}", vbo);

    return {
        .vbo = vbo,
        .p0 = p0,
        .p1 = p1,
        .shader = nullptr,
    };
}

bool Rectangle::draw() {
    if(!this->shader) {
        LOG_ERR("Rectangle w/ vbo {} has no bound shader", this->vbo);
        return false;
    }
    this->shader->use();
    glBindBuffer(GL_ARRAY_BUFFER, this->vbo);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*4,nullptr);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    return true;
}

bool Rectangle::bind_shader(Shader *shader) {
    this->shader = shader;
    return true;
}
