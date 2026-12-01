#version 460 core

in  vec2 texCoord;
out vec4 frag_color;

void main() {
    float checkSize = 8;
    float fmodResult = mod(floor(checkSize*texCoord.x) + floor(checkSize*texCoord.y), 2.0);
    vec4 col = vec4(1.f, 0.f, 1.f, 1.f);
    frag_color = col * (vec4(max(sign(fmodResult), 0))*vec4(1.f));
}

