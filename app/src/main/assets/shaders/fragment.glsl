#version 300 es

in vec3 ex_Color;

out vec4 out_Color;

void main(void){
   out_Color = vec4(ex_Color, 1);
}