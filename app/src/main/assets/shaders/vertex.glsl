#version 300 es

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 Model;
uniform mat4 VP;
uniform mat3 NormalMatrix;

out vec3 FragPos;
out vec3 Normal;

void main(void){
    FragPos = vec3(Model * vec4(position, 1));
    Normal = NormalMatrix * normal;
    //Normal = mat3(transpose(inverse(Model))) * normal; //TODO not efficient
    gl_Position = VP * Model * vec4(position, 1);
}