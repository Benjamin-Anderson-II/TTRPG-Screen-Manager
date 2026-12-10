#pragma once

#include "types.h"
#include "shader.h"
#include "texture.h"

/* A default Rectangle has points at:
 * { -1, -1,
 *   -1,  1,
 *    1, -1,
 *    1,  1, }
 */
struct Rect {
    /* Member Variables */
    uvec2    p0;
    uvec2    p1;
    Shader  *shader;
    Texture *texture;
    u32      vbo;

    /* Member Functions */
    // static Rect create(f32 x=0, f32 y=0, f32 w=1, f32 h=1, Shader *shader=nullptr);
                    // void * because #include wants to ruin my life
    static Rect create(void *win,
                       u32 x=0, u32 y=0,
                       u32 w=1, u32 h=1,
                       Shader *shader=nullptr,
                       Texture *texture=nullptr);
    bool draw();
    void change_pos(vec2 p0, vec2 p1);
    bool bind_shader(Shader *shader);
    bool bind_texture(Texture *texture);
    void destroy();
};
