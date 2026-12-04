#pragma once

#include <glad/gl.h>
#include <glm/vec2.hpp>

#include "shader.h"

/* A default Rectangle has points at:
 * { -1, -1,
 *   -1,  1,
 *    1, -1,
 *    1,  1, }
 * 
 * The transform describes how different it is from that and in what ways
 */
struct Rectangle {
    /* Member Variables */
    GLuint vbo;
    glm::vec2 p0, p1;
    Shader *shader;
    // Texture *texture;

    /* Member Functions */
    static Rectangle create(float x=0, float y=0, float w=1, float h=1);
    bool draw();
    void change_pos(glm::vec2 p0, glm::vec2 p1);
    bool bind_shader(Shader *shader);
    void destroy();
};
