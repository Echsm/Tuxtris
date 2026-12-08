
out vec4 FragColor;
flat in int type;
in vec2 texture_pos;


in float time_since_freeze;

const vec3 iceColor = vec3(0.839, 1.0, 0.98);

uniform vec3 colorI;
uniform vec3 colorJ;
uniform vec3 colorL;
uniform vec3 colorO;
uniform vec3 colorS;
uniform vec3 colorZ;
uniform vec3 colorT;

void main()
{
    vec3 color;
    switch (type % 100) {
        case 1: // I
            color = colorI; //vec3(0.0, 1.0, 1.0);
            break;
        case 2: // J
            color = colorJ;
            break;
        case 3: // L
            color = colorL;
            break;
        case 4: // O
            color = colorO;
            break;
        case 5: // S
            color = colorS;
            break;
        case 6: // T
            color = colorT;
            break;
        case 7: // Z
            color = colorZ;
            break;
        case 8: // Drop Shadow
            color = vec3(0.5, 0.5, 0.5);
            break;
    };

    vec3 colored = vec3(generate_base_block_texture(texture_pos,type,color));
    float distance_to_center = distance(vec2(0.5, 0.5), texture_pos) * 1.4;
    float progress = 1.0 * distance_to_center + 0.2;
    FragColor = vec4(mix(colored, iceColor, progress), 0.7);
    //FragColor = vec4(0.839, 1.0, 0.98, 0.6);



}
