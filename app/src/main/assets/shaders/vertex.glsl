#version 300 es

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoords;

uniform mat4 Model;
uniform mat4 V;
uniform mat4 P;
uniform mat4 NormalMatrix;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

void main(void){
    vec4 vertPos4 = V * Model * vec4(position, 1.0);
    FragPos = vec3(vertPos4);
    Normal = vec3(V * NormalMatrix * vec4(normal, 0));
    TexCoords = texCoords;
    gl_Position = P * V * Model * vec4(position, 1);
}