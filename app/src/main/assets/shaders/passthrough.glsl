#version 300 es


const float zNear = 1.0;
const float zFar = 1000.0;

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform sampler2D depthTexture;
uniform mat4 g_previousViewProjectionMatrix;
uniform mat4 g_ViewProjectionInverseMatrix;

float linearDepth(float depthSample)
{
    depthSample = 2.0 * depthSample - 1.0;
    float zLinear = 2.0 * zNear * zFar / (zFar + zNear - depthSample * (zFar - zNear));
    return zLinear;
}


void main()
{
    // Get the depth buffer value at this pixel.
    float zOverW = (texture(depthTexture, TexCoords).z);
    // H is the viewport position at this pixel in the range -1 to 1.
    vec4 H = vec4(TexCoords.x * 2.0 - 1.0, TexCoords.y * 2.0 - 1.0, zOverW, 1.0);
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
    vec2 velocity = ((currentPos - previousPos)/10.f).xy;
    int iterations = 2;
    FragColor = texture(screenTexture, TexCoords);
    vec2 texCoord = TexCoords;
    for(int i = 1; i < iterations; ++i, texCoord += velocity)
    {
        FragColor += texture(screenTexture, texCoord);


    }
    FragColor /= float(iterations);

    //FragColor = texture(screenTexture, TexCoords);

    //FragColor = vec4(velocity, 0.0, 1.0);
}