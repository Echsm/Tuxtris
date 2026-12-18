#version 330 core

layout(points) in;
layout (triangle_strip, max_vertices = 4) out;

flat in int char[];
//in vec3 vertexColor[];
flat out int character;
out vec2 texturePos;

uniform float aspect_ratio;
uniform float size;


void main() {
    float charxsize = 1.0/59.0;
    int x1 = (char[0] - 32);
    int x2 = x1 + 1;

    float fx1 = x1 * charxsize;
    float fx2 = x2 * charxsize;


    float size_x = size;
    float size_y = size_x * aspect_ratio;

    character = char[0];


    texturePos = vec2(fx1,0);
    gl_Position = gl_in[0].gl_Position;
    EmitVertex();

    texturePos = vec2(fx1,1);
    gl_Position = gl_in[0].gl_Position + vec4(0.0,-size_y,0.0,0.0);
    EmitVertex();

    texturePos = vec2(fx2,0);
    gl_Position = gl_in[0].gl_Position + vec4(size_x,0.0,0.0,0.0);
    EmitVertex();

    texturePos = vec2(fx2,1);
    gl_Position = gl_in[0].gl_Position + vec4(size_x,-size_y,0.0,0.0);
    EmitVertex();

    EndPrimitive();
}
