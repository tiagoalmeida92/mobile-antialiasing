#version 300 es

precision highp float;

//INPUTS
layout(location = 0) in vec4 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoords;

//OUTPUTS
out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;
out vec4 v_vCurrentPosition;
out vec4 v_vPreviousPosition;

//UNIFORMS
uniform mat4 Model;
uniform mat4 V;
uniform mat4 P;
uniform mat4 u_unjitteredProjectionMatrix;
uniform mat4 NormalMatrix;
uniform vec2 jitter;
uniform mat4 u_mPreviousMVP;
uniform bool calculateVelocity;

void main(void){
    FragPos = vec3(Model * position);
    Normal = mat3(NormalMatrix) * normal;
    TexCoords = texCoords;
    gl_Position = P * V * Model * position;

    //Velocity vectors calculation
    if(calculateVelocity){
        v_vCurrentPosition = u_unjitteredProjectionMatrix * V * Model * position;
        v_vPreviousPosition = u_mPreviousMVP * position;
    }

//    gl_Position.x += jitter.x;
//    gl_Position.y += jitter.y;

}