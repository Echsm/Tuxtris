#version 330 core

layout(points) in;
layout (triangle_strip, max_vertices = 3) out;

flat in int piece_type[];
flat in int direction[];
flat in uint random[];
in float creation_time[];
uniform float current_time;

out vec2 texture_pos;
flat out int type; //check
out float time_since_freeze; //check


const uint MAX_UINT = 0xFFFFFFFFu;

float posy(uint random, float t) {
    float rf = max(float(random) / float(MAX_UINT),0.0) * 0.5;
    return (rf - pow((t-sqrt(rf)),2));
}

float posx(uint random, float t) {
    float rf =  float(random+1.) / float(MAX_UINT+1.);
    return (((rf-0.5) * t) * 0.5 * (float(random % 2u) - 0.5));
}

float angle(uint random, float t) {
    return (float(random % 2u) - 0.5) * t * 2;
}

uniform float aspect_ratio;

void main() {
    type = piece_type[0];
    texture_pos = vec2(0.5,0.5);

    time_since_freeze = current_time - creation_time[0];


    //fragColor = vertexColor[0];

    float sizey = 0.05; // 20 squares cover screen
    float sizex = sizey/ aspect_ratio;



    vec2 t1, t2;
    vec2 t_base = vec2(0.5,0.5);
    vec4 base_pos = gl_in[0].gl_Position + vec4(posx(random[0], time_since_freeze), posy(random[0], time_since_freeze), 0.0,0.0);



    vec4 pos1 = base_pos + vec4(sizex,0.0,0.,0.);
    vec4 pos2 = base_pos + vec4(sizex,sizey,0.,0.);

    switch (direction[0]) {
        case 0:
            pos1 = base_pos + vec4(sizex,0.,0.,0.);
            pos2 = base_pos + vec4(sizex, sizey,0.,0.);
            t1 = vec2(1.,0.5);
            t2 =  vec2(1.,0.);
            break;
        case 1:
            pos1 = base_pos + vec4(sizex, sizey,0.,0.);
            pos2 = base_pos + vec4(0., sizey,0.,0.);
            t1 = vec2(1.,0.);
            t2 =  vec2(0.5,0.);
            break;
        case 2:
            pos1 = base_pos + vec4(0., sizey,0.,0.);
            pos2 = base_pos + vec4(-sizex, sizey,0.,0.);
            t1 = vec2(0.5,0.);
            t2 =  vec2(0.,0.);
            break;
        case 3:
            pos1 = base_pos + vec4(-sizex, sizey,0.,0.);
            pos2 = base_pos + vec4(-sizex, 0.,0.,0.);
            t1 = vec2(0.,0.);
            t2 =  vec2(0.,0.5);
            break;
        case 4:
            pos1 = base_pos + vec4(-sizex,0.,0.,0.);
            pos2 = base_pos + vec4(-sizex, -sizey,0.,0.);
            t1 = vec2(0.,0.5);
            t2 =  vec2(0.,1.);
            break;
        case 5:
            pos1 = base_pos + vec4(-sizex, -sizey,0.,0.);
            pos2 = base_pos + vec4(0., -sizey,0.,0.);
            t1 = vec2(0.,1.);
            t2 =  vec2(0.5,1.);
            break;
        case 6:
            pos1 = base_pos + vec4(0., -sizey,0.,0.);
            pos2 = base_pos + vec4(sizex, -sizey,0.,0.);
            t1 = vec2(0.5,1.);
            t2 =  vec2(1.,1.);
            break;
        case 7:
            pos1 = base_pos + vec4(sizex, -sizey,0.,0.);
            pos2 = base_pos + vec4(sizex, 0.,0.,0.);
            t1 = vec2(1.,1.);
            t2 =  vec2(1.,0.5);
            break;

    }



    vec4 center = (base_pos + pos1 + pos2) / 3.;

    vec4 base0 = base_pos - center;
    vec4 pos10 = pos1 - center;
    vec4 pos20 = pos2 - center;


    float a = angle(random[0], time_since_freeze);
    mat4 rotation_mat = mat4(
        cos(a),-sin(a),   0.,    0.,
        sin(a), cos(a),   0.,    0.,
        0.,    0.,        1.,    0.,
        0.,    0.,        0.,    1.
    );

    base_pos = (rotation_mat * base0) + center;
    pos1 =  (rotation_mat * pos10) + center;
    pos2 =  (rotation_mat * pos20) + center;


    //ROTATE SHARDS based on random[] and time_since_freeze
    texture_pos = t_base;
    gl_Position = base_pos;
    EmitVertex();
    texture_pos = t1;
    gl_Position = pos1;
    EmitVertex();
    texture_pos = t2;
    gl_Position = pos2;
    EmitVertex();




    EndPrimitive();

}
