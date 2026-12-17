#version 330 core



out vec4 FragColor;
flat in int character;
in vec2 texturePos;
uniform sampler2D textTexture;

void main()
{
    vec3 color;


    float colored = texture(textTexture, texturePos).r;


    FragColor = vec4(colored, colored, colored, colored == 1.0 ? 0.0 : 1.0);
}
