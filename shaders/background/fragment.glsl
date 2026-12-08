#version 330 core
out vec4 FragColor;

in vec2 texturePos;
uniform sampler2D ourTexture;
void main()
{
    FragColor = texture(ourTexture, texturePos);
    //FragColor = vec4(texturePos.x,texturePos.y,0.0,1.0);
}
