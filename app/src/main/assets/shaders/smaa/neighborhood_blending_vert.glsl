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

vec2 flipTexCoord(in vec2 tc) {
    return tc * vec2(1.0, -1.0) + vec2(0.0, 1.0);
}

void main() {
    TexCoords = flipTexCoord(aTexCoords);
    offset = vec4(0.0, 0.0, 0.0, 0.0);
    SMAANeighborhoodBlendingVS(TexCoords, offset);
    gl_Position = vec4(aPos.x, -aPos.y, 1.0, 1.0);

}