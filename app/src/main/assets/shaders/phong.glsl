#version 300 es

out vec4 FragColor;
//out vec2 Velocity;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;
in vec4 CurrPosition;
in vec4 PrevPosition;

uniform vec3 viewPos;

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

uniform Material material;

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform Light light;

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

    //velocity buffer
    //vec2 Velocity = (CurrPosition.xy / CurrPosition.w) - (PrevPosition.xy / PrevPosition.w);
    //Velocity *= 0.5;
    //Velocity.y *= -1.0;

    //FragColor = vec4(Velocity, 0.0f, 1.0f);
}