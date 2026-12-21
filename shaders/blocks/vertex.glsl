#version 330 core
//uniform mat4 MVP;

//layout (location = 0) in ivec2 position;
layout (location = 0) in int type;
layout (location = 1) in int animation;

flat out int piece_type;

uniform float aspect_ratio;


uniform ivec2 startpos;
uniform int rowsize;
uniform int startid;
void main() {


    piece_type = type;

    //    -0.8 + 0.1
    //const float aspect_ratio = 16.0/9.0;

    int adjusted_id = gl_VertexID - startid;

    int posx = (adjusted_id % rowsize);
    int posy = ((adjusted_id - posx) / rowsize);
    float size_y = 2.0 / 20.0;
    float size_x = size_y / aspect_ratio;




    gl_Position = vec4(
         0.05 * sin(2. * 3.141 * animation / 256.) + size_x *(posx + startpos.x - 4.5),//(2.0 * (position.x/10.0)  - 1.0) * (9.0/32.0) + (2.0/10.0/2.0),
        -size_y * (posy + startpos.y + 0.5) + 1.0,//-(2.0* (position.y-2)/20.0-1.0  +  (2.0/20.0/2.0)),
        0.0,
        1.0
    );

    //switch (type) {
    //    case 1: // I
    //        vertexColor = vec3(0.0,1.0,1.0);
    //        break;
    //    case 2: // J
    //        vertexColor = vec3(0.0,0.0,1.0);
    //        break;
    //    case 3: // L
    //        vertexColor = vec3(1.0,0.5,0.0);
    //        break;
    //    case 4: // O
    //        vertexColor = vec3(1.0,1.0,0.0);
    //        break;
    //    case 5: // S
    //        vertexColor = vec3(0.0,1.0,0.0);
    //        break;
    //    case 6: // T
    //        vertexColor = vec3(1.0,0.0,1.0);
    //        break;
    //    case 7: // Z
    //        vertexColor = vec3(1.0,0.0,0.0);
    //        break;
    //    case 8: // Drop Shadow
    //        vertexColor = vec3(0.5,0.5,0.5);
    //}

};
