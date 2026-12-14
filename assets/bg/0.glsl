#version 330 core
out vec4 FragColor;

uniform float time;
in vec2 texturePos;
void main()
{
    //FragColor = texture(ourTexture, texturePos);
    FragColor = vec4(sin(time + sqrt(2.) * texturePos.x),sin(time - 2.* texturePos.y),0.0,1.0);
}
