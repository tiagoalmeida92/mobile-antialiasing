#version 300 es

// INPUT
in vec4 v_vCurrentPosition;
in vec4 v_vPreviousPosition;

// OUTPUT
out vec4 Velocity;

// UNIFORMS
uniform mat4 g_ViewProjectionInverseMatrix;
uniform mat4 g_previousViewProjectionMatrix;

#ifndef SMAA_FLIP_Y
#define SMAA_FLIP_Y 0
#endif

// Constants
#define EPSILON 0.001
const vec2 VHALF =  vec2(0.5, 0.5);
const vec2 VONE  =  vec2(1.0, 1.0);
const vec2 VTWO  =  vec2(2.0, 2.0);
const float u_fK = 4.0;

// Bias/scale helper functions
vec2 readBiasScale(vec2 v)
{
    return v * VTWO - VONE;
}

vec2 writeBiasScale(vec2 v)
{
    return (v + VONE) * VHALF;
}

void main()
{

    vec2 vQX = ((v_vCurrentPosition.xy / v_vCurrentPosition.w)
              - (v_vPreviousPosition.xy/ v_vPreviousPosition.w));
    float fLenQX = length(vQX);

    float fWeight = max(0.5, min(fLenQX, u_fK));
    fWeight /= ( fLenQX + EPSILON );

    vQX *= fWeight;

    Velocity = vec4(writeBiasScale(vQX), 0.5, 1.0);  // <- 0.5 to keep gray at 0

}