#version 330 core

layout (location = 0) in ivec2 position;
layout (location = 1) in int type;


flat out int piece_type;
uniform vec2 start_pos;
uniform float size;
uniform float aspect_ratio;

void main() {

    float sizey = size; // 20 squares cover screen
    float sizex = sizey/ aspect_ratio;
    piece_type = type;
    gl_Position = vec4( start_pos.x + sizex * position.x,  start_pos.y -sizey * position.y, 0.0, 1.0);
}

