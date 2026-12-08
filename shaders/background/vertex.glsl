#version 330 core
//uniform mat4 MVP;

layout (location = 0) in ivec2 position;

out vec2 texturePos;

void main() {
    vec2 pos = vec2(position);

    texturePos = (pos + vec2(1.0,1.0)) / 2.0;
    texturePos.y = 1.0 - texturePos.y;
    gl_Position = vec4(position.x,position.y,0.0,1.0);
};
