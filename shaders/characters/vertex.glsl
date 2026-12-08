#version 330 core
//uniform mat4 MVP;

layout (location = 0) in ivec2 position;
layout (location = 1) in int character;


flat out int char;

void main() {
    char = character;
    gl_Position = vec4(
        (position.x / 20.0) - 1.0 + 0.025,
        (position.y / 20.0),
        0.0,
        1.0
    );

};
