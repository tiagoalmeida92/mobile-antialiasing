#version 300 es

precision highp float;

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;
out vec2 pixcoord;
out vec4 offset0;
out vec4 offset1;
out vec4 offset2;

uniform sampler2D screenTexture;
uniform vec4 inverseScreenSize;

#define SMAA_GLSL_3
#define SMAA_PRESET_HIGH
#define SMAA_RT_METRICS inverseScreenSize
#define SMAA_INCLUDE_VS 1
#define SMAA_INCLUDE_PS 0

#include "shaders/smaa/smaa.glsl"

vec2 flipTexCoord(in vec2 tc) {
    return tc * vec2(1.0, -1.0) + vec2(0.0, 1.0);
}

void main() {

    TexCoords = flipTexCoord(TexCoords);

    vec4 offsets[3];
    offsets[0] = vec4(0.0, 0.0, 0.0, 0.0);
    offsets[1] = vec4(0.0, 0.0, 0.0, 0.0);
    offsets[2] = vec4(0.0, 0.0, 0.0, 0.0);
    pixcoord = vec2(0.0, 0.0);
    SMAABlendingWeightCalculationVS(TexCoords, pixcoord, offsets);
    offset0 = offsets[0];
    offset1 = offsets[1];
    offset2 = offsets[2];
    gl_Position = vec4(aPos.x, -aPos.y, 1.0, 1.0);
}
