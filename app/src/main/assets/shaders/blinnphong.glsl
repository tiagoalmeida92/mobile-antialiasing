#version 300 es

const float lightPower = 40.0;

out vec4 FragColor;

in vec3 normalInterp;
in vec3 vertPos;
in vec2 TexCoords;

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
    vec3 diffuseColor;
    if(material.hasDiffuseTexture){
        diffuseColor = vec3(texture(material.diffuseTexture, TexCoords));
    }else{
        diffuseColor = material.diffuse;
    }

    vec3 specColor;
    if(material.hasSpecularTexture){
        specColor = vec3(texture(material.specularTexture, TexCoords));
    }else{
        specColor = material.specular;
    }


    vec3 normal = normalize(normalInterp);
    vec3 lightDir = light.position - vertPos;
    float distance = length(lightDir);
    distance = distance * distance;
    lightDir = normalize(lightDir);

    float lambertian = max(dot(lightDir,normal), 0.0);
    float specular = 0.0;

    if(lambertian > 0.0) {

        vec3 viewDir = normalize(-vertPos);

        // this is blinn phong
        vec3 halfDir = normalize(lightDir + viewDir);
        float specAngle = max(dot(halfDir, normal), 0.0);
        specular = pow(specAngle, material.shininess);
    }

     vec3 colorLinear = light.ambient * diffuseColor +
                         diffuseColor * lambertian * light.diffuse * lightPower / distance +
                         specColor * specular * light.specular * lightPower / distance;
     FragColor = vec4(colorLinear, 1);
}