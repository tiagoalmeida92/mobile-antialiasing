#version 300 es

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoords;

uniform mat4 Model;
uniform mat4 VP;
uniform mat3 NormalMatrix;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

void main(void){
    FragPos = vec3(Model * vec4(position, 1));
    Normal = NormalMatrix * normal;
    TexCoords = texCoords;
    gl_Position = VP * Model * vec4(position, 1);
}