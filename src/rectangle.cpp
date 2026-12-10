#include <glad/gl.h>

#include "rectangle.h"
#include "log.h"
#include "state.h"
#include "window.h"

// @Feature: I want the user to be able to specify which vbo flags they want
// when creating a rectangle (mostly whether it should have dynamic or static storage)
Rect Rect::create(void *window, u32 x, u32 y, u32 w, u32 h, Shader *shader, Texture *texture) {
    Window *win = (Window *)window;
    u32 vao = win->rects_vao;
    u32 vbo;
    Shader *bound_shader = shader;
    // @Correctness: if a rectangle is removed from the middle of the array, num_rects
    // will decrement. Then, the next rectangle to be created will overwrite the last 
    // rectangle in the array
    u32 bindingIdx = win->num_rects;

    /* [0-w] => [-1,1] : 2x/w - 1 */
    float vertices[16] = { (2*(float)x/(float)win->width)-1,     (2*(float)y/(float)win->height)-1,      0,  0,
                           (2*(float)(x+w)/(float)win->width)-1, (2*(float)y/(float)win->height)-1,      1,  0,
                           (2*(float)x/(float)win->width)-1,     (2*(float)(y+h)/(float)win->height)-1,  0,  1,
                           (2*(float)(x+w)/(float)win->width)-1, (2*(float)(y+h)/(float)win->height)-1,  1,  1, };

    // Check if there's already a vbo bound to this binding index
    i32 bufId = 0;
    glGetVertexArrayIndexediv(vao, bindingIdx, GL_VERTEX_BINDING_BUFFER, &bufId);

    if(bufId) {
        // if yes, change the data
        vbo = bufId;
        // glBindBuffer(GL_ARRAY_BUFFER, vbo);
        // glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glNamedBufferSubData(vbo, 0, sizeof(vertices), vertices); // I think this is the DSA way of things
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

    if(bound_shader == nullptr) {
        if(ctx_mngr.shader_catalog.shaders.count("default") != 0) {
            bound_shader = &ctx_mngr.shader_catalog.shaders.at("default");
        } else {
            LOG_ERR("No Default Shader to Bind!");
            return {};
        }
    } else {
        bound_shader = shader;
    }

    return {
        .p0      = uvec2(x,y),
        .p1      = uvec2(x+w,y+h),
        .shader  = bound_shader,
        .texture = texture, // there is no default texture
        .vbo     = vbo,
    };
}

bool Rect::draw() {
    if(this->vbo == 0) {
        LOG_ERR("Rectangle has vbo: 0");
        return false;
    }
    if(!this->shader) {
        LOG_ERR("Rectangle w/ vbo {} has no bound shader", this->vbo);
        return false;
    }
    this->shader->use(this->texture);
    glBindBuffer(GL_ARRAY_BUFFER, this->vbo);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(float)*4,nullptr);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    return true;
}

bool Rect::bind_shader(Shader *shader) {
    this->shader = shader;
    return true;
}

bool Rect::bind_texture(Texture *texture) {
    this->texture = texture;
    return true;
}

// @Speed: when there's more going on, check if this is slower than just having
// p0 and p1 be uniform variables passed into the shaders, or some other alternative
//  Currently, having it this way forces all of the rectangles to use dynamic GPU memory
/* @Broken: has not been updated to use the new uvec2 Rect schema */
void Rect::change_pos(vec2 p0, vec2 p1) {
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
//                            discarding after glDeleteBuffers was called)
// @Fix: Removing call to glDeleteBuffers. The rectangles will instead check on
// creation if the binding index is already in use and either change or allocate data
// accordingly
void Rect::destroy() {
    LOG_NOTE("RECTANGLE DESTROYED: vbo {}", this->vbo);
    // glDeleteBuffers(1, &this->vbo);
    this->shader = nullptr;
    this->vbo = 0;
    this->p0 = vec2(0, 0);
    this->p1 = vec2(0, 0);
}
