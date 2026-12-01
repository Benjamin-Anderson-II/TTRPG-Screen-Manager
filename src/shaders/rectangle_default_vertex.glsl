#version 460 core

layout (location = 0) in vec2 a_pos;

out vec2 texCoord;
uniform mat3 transMat;

void main() {
    vec3 transformed_pos = vec3(a_pos, 0.0) * transMat;
    gl_Position = vec4(transformed_pos, 1.0);
    texCoord = (vec2(gl_Position.x, gl_Position.y) + vec2(1.0)) / vec2(2.0);
}
