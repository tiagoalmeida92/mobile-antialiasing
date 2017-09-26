#version 300 es

layout(location = 0) in vec4 in_Position;
layout(location = 4) uniform mat4 MVP;

void main(void){
    gl_Position = MVP * in_Position;
}