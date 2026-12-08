#version 330 core

vec3 generate_base_block_texture(vec2 texture_pos, int type, vec3 color) {

    float gradient_intensity = (texture_pos.x + texture_pos.y) / 2.;

    if (texture_pos.x < 0.1 || texture_pos.y < 0.1 || texture_pos.x > 0.9 || texture_pos.y > 0.9) return color * sqrt(1.-gradient_intensity);
    else return color * sqrt(gradient_intensity);

}
