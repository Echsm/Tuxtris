

out vec4 FragColor;
flat in int type;
in vec2 texturePos;
uniform sampler2D ourTexture;

uniform float freeze_animation_progress;



uniform vec3 colorI;
uniform vec3 colorJ;
uniform vec3 colorL;
uniform vec3 colorO;
uniform vec3 colorS;
uniform vec3 colorZ;
uniform vec3 colorT;

// THIS CODE HAS TO BE COPIED TO SHARDS/GEOMETRY

const vec3 iceColor = vec3(0.839, 1.0, 0.98);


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

    if (type == 16) {
        FragColor = vec4(0.0, 0.0, 0.0, 0.5);
    } else {

        vec3 colored = generate_base_block_texture(texturePos, type,color);

        //vec3 colored = texture(ourTexture, texturePos).x * fragColor;

        if (type > 200 ) {

            FragColor = vec4(color.x, color.y, color.z, 0.25);
        }
        else if (type < 100) {
            FragColor = vec4(colored.x, colored.y, colored.z, 1.0);
        } else {
            float distance_to_center = distance(vec2(0.5, 0.5), texturePos) * 1.4;

            float progress = freeze_animation_progress * distance_to_center + 0.2;

            FragColor = vec4(mix(colored, iceColor, progress), 1.0);
        }
    }
}
