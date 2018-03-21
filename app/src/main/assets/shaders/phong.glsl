#version 300 es

precision highp float;

// Constants
#define EPSILON 0.001
const vec2 VHALF =  vec2(0.5, 0.5);
const vec2 VONE  =  vec2(1.0, 1.0);
const vec2 VTWO  =  vec2(2.0, 2.0);
const float u_fK = 1.0;

// Bias/scale helper functions
vec2 readBiasScale(vec2 v)
{
    return v * VTWO - VONE;
}

vec2 writeBiasScale(vec2 v)
{
    return (v + VONE) * VHALF;
}

struct Material {
    vec3 ambient;
    bool hasDiffuseTexture;
    sampler2D diffuseTexture;
    vec3 diffuse;
    bool hasSpecularTexture;
    sampler2D specularTexture;
    vec3 specular;
    float shininess;
};

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

//INPUTS
in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;
in vec4 v_vCurrentPosition;
in vec4 v_vPreviousPosition;

//OUTPUTS
layout(location = 0) out vec4 FragColor;
layout(location = 1) out vec4 VelocityVector;


//UNIFORMS
uniform vec3 viewPos;
uniform Material material;
uniform Light light;
uniform bool calculateVelocity;
uniform float u_fHalfExposureXFramerate;

void main()
{
    // ambient
    vec3 ambient;
     if(material.hasDiffuseTexture){
        ambient = light.ambient * vec3(texture(material.diffuseTexture, TexCoords));
     }else{
        ambient = light.ambient * material.ambient;
     }


    // diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse;
    if(material.hasDiffuseTexture){
        diffuse = light.diffuse * diff * vec3(texture(material.diffuseTexture, TexCoords));
    }else{
        diffuse = light.diffuse * (diff * material.diffuse);
    }

    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular;

     if(material.hasSpecularTexture){
        specular = light.specular * spec * vec3(texture(material.specularTexture, TexCoords));
     }else{
        specular = light.specular * (spec * material.specular);
     }

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);


    //Velocity vector calculation
    if(calculateVelocity){
        vec2 vQX = ((v_vCurrentPosition.xy / v_vCurrentPosition.w)
                      - (v_vPreviousPosition.xy/ v_vPreviousPosition.w))
                      * u_fHalfExposureXFramerate;
        float fLenQX = length(vQX);

        float fWeight = max(0.5, min(fLenQX, u_fK));
        fWeight /= ( fLenQX + EPSILON );

        vQX *= fWeight;

        VelocityVector = vec4(writeBiasScale(vQX), 0.5, 1.0);
        //FragColor = VelocityVector;
    }
}