#pragma once

#include "types.h"
#include "shader.h"

/* A default Rectangle has points at:
 * { -1, -1,
 *   -1,  1,
 *    1, -1,
 *    1,  1, }
 */
struct Rect {
    /* Member Variables */
    u32    vbo;
    vec2   p0;
    vec2   p1;
    Shader *shader;

    /* Member Functions */
    static Rect create(f32 x=0, f32 y=0, f32 w=1, f32 h=1);
    bool draw();
    void change_pos(vec2 p0, vec2 p1);
    bool bind_shader(Shader *shader);
    void destroy();
};
