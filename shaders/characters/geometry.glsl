#version 330 core

layout(points) in;
layout (triangle_strip, max_vertices = 4) out;

flat in int char[];
out vec2 texturePos;


uniform float aspect_ratio;

void main() {
    const float font_aspect_ratio = 7./13.;
    //fragColor = vertexColor[0];
    int c = char[0];
    float sizex = 0.025;


    float sizey = aspect_ratio * sizex / font_aspect_ratio; // 20 squares cover screen




    texturePos = vec2(c / 128.0,1);
    gl_Position = gl_in[0].gl_Position + vec4(-sizex,-sizey,0.0,0.0);
    EmitVertex();

    texturePos = vec2(c / 128.0,0);

    gl_Position = gl_in[0].gl_Position + vec4(-sizex,sizey,0.0,0.0);
    EmitVertex();
    texturePos = vec2((c+1)/128.0,1);

    gl_Position = gl_in[0].gl_Position + vec4(sizex,-sizey,0.0,0.0);
    EmitVertex();

    texturePos = vec2((c+1)/128.0,0);

    gl_Position = gl_in[0].gl_Position + vec4(sizex,sizey,0.0,0.0);
    EmitVertex();


    EndPrimitive();

}
