#version 300 es

precision highp float;

in vec2 TexCoords;
in vec4 offset;

out vec4 outColor;

uniform sampler2D colorTex;
uniform sampler2D colorTexPrev;
uniform sampler2D velocityTex;
uniform sampler2D velocityTexPrev;
uniform vec4 screenMetrics;

#include "shaders/smaa/shaderDefines.glsl"
#define SMAA_INCLUDE_VS 0
#define SMAA_INCLUDE_PS 1
#define SMAA_REPROJECTION 1
#define DEBUG_VELOCITY 0


#include "shaders/smaa/smaa.glsl"

void main(){
//    outColor = texture(velocityTex, TexCoords);
//    outColor = texture(velocityTexPrev, TexCoords);
//    outColor = texture(colorTex, TexCoords);
//    outColor = texture(colorTexPrev, TexCoords);
    outColor = SMAAResolvePS(TexCoords, colorTex, colorTexPrev
        #if SMAA_REPROJECTION
        , velocityTex , velocityTexPrev
        #endif
    );
}