#version 300 es

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoords;

uniform mat4 Model;
uniform mat4 V;
uniform mat4 P;
uniform mat4 NormalMatrix;
uniform vec2 jitter;
uniform mat4 prevMVP;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 CurrPosition;
out vec4 PrevPosition;

void main(void){
    FragPos = vec3(Model * vec4(position, 1));
    Normal = mat3(NormalMatrix) * normal;
    TexCoords = texCoords;
    gl_Position = P * V * Model * vec4(position, 1);
    gl_Position.x += jitter.x;
    gl_Position.y += jitter.y;
    CurrPosition = gl_Position;
    PrevPosition = prevMVP * vec4(position, 1);

}