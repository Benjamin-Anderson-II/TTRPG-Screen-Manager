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

// @Feature: I want the user to be able to specify which vbo flags they want
// when creating a rectangle (mostly whether it should have dynamic or static storage)
Rectangle Rectangle::create(float x, float y, float w, float h) {
    // params are given on the bounds [0,1], but NDC is [-1,1], 
    // so we need to transform them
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

    float vertices[16] = { p0.x,  p0.y,  0,  0,
                           p1.x,  p0.y,  1,  0,
                           p0.x,  p1.y,  0,  1,
                           p1.x,  p1.y,  1,  1, };

    // Check if there's already a vbo bound to this binding index
    GLint bufId = 0;
    glGetVertexArrayIndexediv(vao, bindingIdx, GL_VERTEX_BINDING_BUFFER, &bufId);

    if(bufId) {
        // if yes, change the data
        vbo = bufId;
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    } else {
        // if no, allocate it
        glCreateBuffers(1, &vbo);
        glNamedBufferStorage(vbo, sizeof(vertices), vertices, GL_DYNAMIC_STORAGE_BIT);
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
    }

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

// @Speed: when there's more going on, check if this is slower than just having
// p0 and p1 be uniform variables passed into the shaders, or some other alternative
//  Currently, having it this way forces all of the rectangles to use dynamic GPU mem
void Rectangle::change_pos(glm::vec2 p0, glm::vec2 p1) {
    this->p0 = p0;
    this->p1 = p1;
    float data[16] = { p0.x, p0.y, 0, 0,
                       p1.x, p0.y, 1, 0,
                       p0.x, p1.y, 0, 1,
                       p1.x, p1.y, 1, 1 };
    glBindBuffer(GL_ARRAY_BUFFER, this->vbo);
    glNamedBufferSubData(this->vbo, 0, sizeof(data), data);
}

// @Bug: The call to glDeleteBuffers() causes all fragment shaders that refer to
// textures used by other VBOs bound to the same VAO to invalidate: printing the
// average value of all colors in the texture to the screen.
//  Note: The fragment shader for these doesn't run at all, though the texture unit
//  seems to be correctly bound, as the color of the rect is the average color of the
//  currently bound texture. (I tried discarding half of the screen, and it stopped 
//                            working after glDeleteBuffers was called)
// @Fix: Removing call to glDeleteBuffers. The rectangles will instead check on
// creation if the binding index is already in use and either change or allocate data
// accordingly
void Rectangle::destroy() {
    LOG_NOTE("RECTANGLE DESTROYED: vbo {}", this->vbo);
    // glDeleteBuffers(1, &this->vbo);
    this->shader = nullptr;
    this->vbo = 0;
    this->p0 = glm::vec2(0);
    this->p1 = glm::vec2(0);
}
