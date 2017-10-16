#version 300 es

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform float aaSamples;

void main()
{
    int aaSamplesXY = int(sqrt(aaSamples));

    int fragX = int(gl_FragCoord.x);
    int fragY = int(gl_FragCoord.y);

//    float aaWidth = 3840.0;
//    float aaHeight = 2160.0;
//    float width = 1920.0;
//    float height = 1080.0;

    //FragColor = texelFetch(screenTexture, ivec2(fragX, fragY), 0);

    for(int i = 0; i < aaSamplesXY; i++){
        for(int j = 0; j < aaSamplesXY; j++){

            int xCoord = fragX * aaSamplesXY + i;
            int yCoord = fragY * aaSamplesXY + j;
            FragColor += texelFetch(screenTexture, ivec2(xCoord, yCoord), 0);
        }
    }
    FragColor /= aaSamples;
}