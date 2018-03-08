#version 300 es

// INPUT
in vec4 v_vCurrentPosition;
in vec4 v_vPreviousPosition;

out vec4 Velocity;


uniform sampler2D depthTexture;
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

/*    // Get the depth buffer value at this pixel.
    float zOverW = (texture(depthTexture, TexCoords).x);
    // H is the viewport position at this pixel in the range -1 to 1.
    float x = TexCoords.x * 2.0 - 1.0;
    #if SMAA_FLIP_Y
    float y = (1.0 - TexCoords.y) * 2.0 - 1.0;
    #else
    float y = TexCoords.y * 2.0 - 1.0;
    #endif
    vec4 H = vec4(x, y, zOverW, 1);
    // Transform by the view-projection inverse.
    vec4 D = H * g_ViewProjectionInverseMatrix;
    // Divide by w to get the world position.
    vec4 worldPos = D / D.w;

    // Current viewport position
    vec4 currentPos = H;
    // Use the world position, and transform by the previous view-
    // projection matrix.
    vec4 previousPos = worldPos * g_previousViewProjectionMatrix;
    // Convert to nonhomogeneous points [-1,1] by dividing by w.
    previousPos /= previousPos.w;
    // Use this frame's position and last frame's to compute the pixel
    // velocity.
    Velocity = vec4(((currentPos - previousPos)).xy / 50.0, 0.0f, 0.0f);*/
}