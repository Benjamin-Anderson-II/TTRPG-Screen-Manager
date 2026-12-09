#version 460 core

layout (location = 0) in vec2 a_pos;

out vec2 texCoord;

void main() {
    gl_Position = vec4(a_pos, 0.0, 1.0);
    texCoord = (vec2(gl_Position.x, gl_Position.y) + vec2(1.0)) / vec2(2.0);
}
