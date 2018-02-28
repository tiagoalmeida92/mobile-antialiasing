#version 300 es

precision highp float;

in vec2 TexCoords;
in vec2 pixcoord;
in vec4 offset0;
in vec4 offset1;
in vec4 offset2;

out vec4 outColor;

uniform sampler2D edgesTex;
uniform sampler2D areaTex;
uniform sampler2D searchTex;
uniform vec4 inverseScreenSize;

#define SMAA_GLSL_3
#define SMAA_PRESET_HIGH
#define SMAA_RT_METRICS inverseScreenSize
#define SMAA_INCLUDE_VS 0
#define SMAA_INCLUDE_PS 1

#include "shaders/smaa/smaa.glsl"


void main() {
    vec4 offsets[3];
    offsets[0] = offset0;
    offsets[1] = offset1;
    offsets[2] = offset2;
    //outColor = vec4(texture(edgesTex, TexCoords).rgb, 1.0f);
    outColor = SMAABlendingWeightCalculationPS(TexCoords, pixcoord, offsets, edgesTex, areaTex, searchTex, vec4(0.0, 0.0, 0.0, 0.0));
}
