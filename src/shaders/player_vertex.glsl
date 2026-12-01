#version 460 core

layout (location = 0) in vec2 a_pos;
layout (location = 1) in vec2 a_tex_coord;

out vec2 tex_coord;
uniform mat3 transMat;

void main() {
    vec3 transformed_pos = vec3(a_pos, 0.0) * transMat;
    gl_Position = vec4(transformed_pos, 1.0);
    tex_coord = a_tex_coord;
}
