#pragma once

#include <glad/gl.h>

#include "shader.h"

struct Rectangle1 {
    GLuint vbo;
    GLuint bind_idx;
    GLfloat x, y, w, h;
    Shader1 *shader;
    // Texture *texture;
};

// No args = fullscreen
bool create_rect();
bool draw_rect(Rectangle1 *rect);
void bind_shader_to_rect(Rectangle1 *rect, Shader1 *shader);
