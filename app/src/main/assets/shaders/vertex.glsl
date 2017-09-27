#version 300 es

layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normal;
layout(location = 4) uniform mat4 MVP;

out vec3 ex_Color;

void main(void){
    gl_Position = MVP * position;
    ex_Color = normal.xyz;
}