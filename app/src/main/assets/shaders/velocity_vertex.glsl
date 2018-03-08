#version 300 es

layout(location = 0) in vec4 a_vPosition;

out vec4 v_vCurrentPosition;
out vec4 v_vPreviousPosition;

uniform mat4 u_mCurrentMVP;   // In SceneVelocityShader
uniform mat4 u_mPreviousMVP;  // In SceneVelocityShader

void main()
{
    v_vCurrentPosition = u_mCurrentMVP * a_vPosition;
    v_vPreviousPosition = u_mPreviousMVP * a_vPosition;

    gl_Position = v_vCurrentPosition;

}