#version 300 es

out vec4 Velocity;
in vec2 TexCoords;

uniform sampler2D depthTexture;
uniform mat4 g_ViewProjectionInverseMatrix;
uniform mat4 g_previousViewProjectionMatrix;


void main()
{
    // Get the depth buffer value at this pixel.
    float zOverW = (texture(depthTexture, TexCoords).z);
    // H is the viewport position at this pixel in the range -1 to 1.
    vec4 H = vec4(TexCoords.x * 2.0 - 1.0, (1.0 - TexCoords.y) * 2.0 - 1.0, zOverW, 1);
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
    Velocity = vec4(((currentPos - previousPos)).xy / 2.0, 0.0f, 0.0f);
}