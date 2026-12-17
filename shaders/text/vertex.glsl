#version 330 core

layout (location = 0) in int data;

flat out int char;

uniform float aspect_ratio;
uniform vec2 startpos;
uniform float size;

void main() {
    char = data;

    float size_x = size;

    gl_Position = vec4(startpos.x + size_x * gl_VertexID, startpos.y, 0.0, 1.0);

};
