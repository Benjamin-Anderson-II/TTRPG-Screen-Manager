#pragma once

#include <glad/gl.h>
#include <glm/mat3x3.hpp>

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
    GLuint vbo;
    GLuint bind_idx;
    glm::mat3 transform;
    Shader *shader;
    // Texture *texture;
};

// No args = fullscreen
bool create_rect(float x = 0, float y = 0, float w = 1, float h = 1);
bool draw_rect(Rectangle *rect);
void bind_shader_to_rect(Rectangle *rect, Shader *shader);
