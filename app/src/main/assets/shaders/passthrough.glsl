#version 300 es

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture;

void main()
{
    FragColor = texture(screenTexture, TexCoords);
    //FragColor = vec4(texture(screenTexture, TexCoords).rg, 0.0, 1.0);
}