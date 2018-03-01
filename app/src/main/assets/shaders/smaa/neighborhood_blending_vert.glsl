#version 300 es

precision highp float;

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;
out vec4 offset;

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
    offset = vec4(0.0, 0.0, 0.0, 0.0);
    SMAANeighborhoodBlendingVS(TexCoords, offset);
    gl_Position = vec4(aPos, 1.0, 1.0);
    #ifdef SMAA_FLIP_Y
    gl_Position.y = -gl_Position.y;
    #endif
}