#version 300 es

layout(location = 0) in vec3 inputPosition;
layout(location = 1) in vec3 inputNormal;
layout(location = 2) in vec2 texCoords;

uniform mat4 Model;
uniform mat4 V;
uniform mat4 P;
uniform mat4 NormalMatrix;

out vec3 vertPos;
out vec3 normalInterp;
out vec2 TexCoords;

void main(void){
    gl_Position = P * V * Model * vec4(inputPosition, 1.0);
    vec4 vertPos4 = Model * vec4(inputPosition, 1.0);
    vertPos = vec3(vertPos4) / vertPos4.w;
    normalInterp = vec3(NormalMatrix * vec4(inputNormal, 0.0));
    TexCoords = texCoords;
}