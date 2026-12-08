#version 330 core

out vec4 FragColor;
in vec2 texturePos;
uniform sampler2D ourTexture;

void main()
{
    vec3 fragColor;
    FragColor = texture(ourTexture, texturePos);

    //FragColor = vec4(fragColor.x, fragColor.y, fragColor.z, 1.0f);

}
