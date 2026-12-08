#version 330 core
//uniform mat4 MVP;

layout (location = 0) in ivec2 position;
layout (location = 1) in int type;
layout (location = 2) in uint random_value;
layout (location = 3) in float creationd_date;

uint pcg_hash(uint inp)
{
    uint state = inp * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

uniform float aspect_ratio;

flat out uint random;
flat out int piece_type;
flat out int direction;
out float creation_time;


void main() {
    random = pcg_hash(uint(gl_VertexID) + random_value);
    piece_type = type;
    direction = gl_VertexID;
    creation_time = creationd_date;


    float size_y = 2.0 / 20.0;
    float size_x = size_y / aspect_ratio;


    //gl_Position = vec4(0.0,0.0,0.0,1.0);
    gl_Position = vec4(
        size_x *(position.x - 4.5),//(2.0 * (position.x/10.0)  - 1.0) * (9.0/32.0) + (2.0/10.0/2.0),
                       -size_y * (position.y - 2.0 + 0.5) + 1.0,//-(2.0* (position.y-2)/20.0-1.0  +  (2.0/20.0/2.0)),
                       0.0,
                       1.0
    );
};
