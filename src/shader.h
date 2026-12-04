#pragma once

#include "texture.h"
#include <glad/gl.h>

// TODO: Implement Shader Library
//  - For now, just a hashmap with with filename as the key should suffice
//
// Separate TODO: Give rectangle the default shader on creation
//          - Additionally, allow different shaders on creation of rect
//          i.e.: create_rect(x, y, w, h, vert="default_vertex", frag="default_frag")
//
// Separate TODO 2: Move Shaders and Textures out of Contexts
//      - This one's gonna require a bit of reading (which sucks),
//        but should make for less copy-pasting later when I'm using the same data
//        in the GM and PC windows

struct Shader {
    GLuint ProgramID;
    Texture *texture;
    // name: string;
    bool use();
    bool bind_texture(Texture *tex);
};

bool create_shader(const char *vertPath, const char *fragPath);
