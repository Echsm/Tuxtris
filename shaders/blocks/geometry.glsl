#version 330 core

layout(points) in;
layout (triangle_strip, max_vertices = 4) out;

flat in int piece_type[];
//in vec3 vertexColor[];
flat out int type;
out vec2 texturePos;

uniform float aspect_ratio;

void main() {
    type = piece_type[0];
    //const float aspect_ratio = 16.0/9.0;

    //fragColor = vertexColor[0];

    float sizey = 0.05; // 20 squares cover screen
    float sizex = sizey/ aspect_ratio;

    texturePos = vec2(0,0);
    gl_Position = gl_in[0].gl_Position + vec4(-sizex,sizey,0.0,0.0);
    EmitVertex();

    texturePos = vec2(0,1);

    gl_Position = gl_in[0].gl_Position + vec4(-sizex,-sizey,0.0,0.0);
    EmitVertex();
    texturePos = vec2(1,0);

    gl_Position = gl_in[0].gl_Position + vec4(sizex,sizey,0.0,0.0);
    EmitVertex();

    texturePos = vec2(1,1);

    gl_Position = gl_in[0].gl_Position + vec4(sizex,-sizey,0.0,0.0);
    EmitVertex();


    EndPrimitive();

}
