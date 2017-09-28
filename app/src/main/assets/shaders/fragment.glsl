#version 300 es

const float Ka = 0.2;
const vec3 lightColor = vec3(1, 1, 1);
const vec3 lightPos = vec3(1.2f, 1.0f, 2.0f);
const vec3 objectColor = vec3(1.0f, 0.5f, 0.3f);

struct Light {
    vec3 lightColor;
    vec3 lightPos;
};

struct Material {
    float Ka;
    float Kd;
};

in vec3 FragPos;
in vec3 Normal;

out vec4 out_Color;

void main(void){
    vec3 ambient = Ka * lightColor;

    //Diffuse component
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    //Specular component
    //TODO

    vec3 result = (ambient + diffuse) * objectColor;

    out_Color = vec4(result, 1);
}