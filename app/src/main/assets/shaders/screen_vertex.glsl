#version 300 es

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;

uniform mat3 scaleMatrix;

void main()
{
    vec3 scaledPos = scaleMatrix * vec3(aPos.x, aPos.y, 0.0f);
    gl_Position = vec4(scaledPos, 1.0f);
    TexCoords = aTexCoords;
}