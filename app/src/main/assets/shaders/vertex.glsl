#version 300 es

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normal;

uniform mat4 Model;
uniform mat4 VP;

out vec3 FragPos;
out vec3 Normal;

void main(void){
    FragPos = vec3(Model * position);
    //Normal = normal; //TODO not efficient
    Normal = mat3(transpose(inverse(Model))) * normal; //TODO not efficient
    gl_Position = VP * vec4(FragPos, 1);
}