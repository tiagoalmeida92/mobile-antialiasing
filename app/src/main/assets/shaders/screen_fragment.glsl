#version 300 es

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float aaSamples;

void main()
{
    int aaFactor = int(sqrt(aaSamples));

    int fragX = int(gl_FragCoord.x);
    int fragY = int(gl_FragCoord.y);

    for(int i = 0; i < aaFactor; i++){
        for(int j = 0; j < aaFactor; j++){

            int xCoord = fragX * aaFactor + i;
            int yCoord = fragY * aaFactor + j;
            FragColor += texelFetch(screenTexture, ivec2(xCoord, yCoord), 0);
        }
    }
    FragColor /= aaSamples;
}