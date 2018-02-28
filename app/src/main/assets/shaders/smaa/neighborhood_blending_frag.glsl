#version 300 es

precision highp float;

in vec2 TexCoords;
in vec4 offset;

out vec4 outColor;

uniform sampler2D colorTex;
uniform sampler2D blendTex;
uniform vec4 screenMetrics;

#define SMAA_GLSL_3
#define SMAA_PRESET_HIGH
#define SMAA_RT_METRICS screenMetrics
#define SMAA_INCLUDE_VS 0
#define SMAA_INCLUDE_PS 1

#include "shaders/smaa/smaa.glsl"

void main(){
    outColor = SMAANeighborhoodBlendingPS(TexCoords, offset, colorTex, blendTex);
}