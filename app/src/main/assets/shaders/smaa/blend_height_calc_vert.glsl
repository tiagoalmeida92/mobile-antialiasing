#version 300 es

precision highp float;

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;
out vec2 pixcoord;
out vec4 offset0;
out vec4 offset1;
out vec4 offset2;

uniform vec4 screenMetrics;

#include "shaders/smaa/shaderDefines.glsl"
#define SMAA_INCLUDE_VS 1
#define SMAA_INCLUDE_PS 0

#include "shaders/smaa/smaa.glsl"

void main() {
    #ifdef SMAA_FLIP_Y
    TexCoords = flipTexCoord(aTexCoords);
    #else
    TexCoords = aTexCoords;
    #endif
    vec4 offsets[3];
    offsets[0] = vec4(0.0, 0.0, 0.0, 0.0);
    offsets[1] = vec4(0.0, 0.0, 0.0, 0.0);
    offsets[2] = vec4(0.0, 0.0, 0.0, 0.0);
    pixcoord = vec2(0.0, 0.0);
    SMAABlendingWeightCalculationVS(TexCoords, pixcoord, offsets);
    offset0 = offsets[0];
    offset1 = offsets[1];
    offset2 = offsets[2];
    gl_Position = vec4(aPos, 1.0, 1.0);
    #ifdef SMAA_FLIP_Y
    gl_Position.y = -gl_Position.y;
    #endif
}
