#pragma once

#include <glad/gl.h>

#include "shader.h"

struct Rectangle {
    GLuint vbo;
    GLuint bind_idx;
    GLfloat x, y, w, h;
    Shader *shader;
    // Texture *texture;
};

// No args = fullscreen
bool create_rect(float x = 0, float y = 0, float w = 1, float h = 1);
bool draw_rect(Rectangle *rect);
void bind_shader_to_rect(Rectangle *rect, Shader *shader);
