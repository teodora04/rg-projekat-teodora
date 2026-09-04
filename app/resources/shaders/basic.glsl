//#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}

//#shader fragment
#version 330 core

#define NUM_SPOT_LIGHTS 3

out vec4 FragColor;

in vec2 TexCoords;
in vec3 Normal;
in vec3 FragPos;

uniform sampler2D texture_diffuse1;
uniform vec3 lightDir;
uniform vec3 viewPos;
uniform vec3 lightColor;

uniform vec3 spotLightPos[NUM_SPOT_LIGHTS];
uniform vec3 spotLightDir[NUM_SPOT_LIGHTS];
uniform vec3 spotLightColor[NUM_SPOT_LIGHTS];
uniform float spotLightCutOff;
uniform float spotLightOuterCutOff;


void main() {
    float ambientStrength = 0.60;
    vec3 ambient = ambientStrength * lightColor;

    vec3 norm = normalize(Normal);
    vec3 lightDirNorm = normalize(-lightDir);
    float diff = max(dot(norm, lightDirNorm), 0.0);
    vec3 diffuse = diff * lightColor;

    float specularStrength = 0.05;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDirNorm, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 totalSpotlight = vec3(0.0);

    for (int i = 0; i < NUM_SPOT_LIGHTS; i++) {
        vec3 lightDirSpot = normalize(spotLightPos[i] - FragPos);

        float theta = dot(lightDirSpot, normalize(-spotLightDir[i]));
        float epsilon = spotLightCutOff - spotLightOuterCutOff;
        float intensity = clamp((theta - spotLightOuterCutOff) / epsilon, 0.0, 1.0);

        float diffSpot = max(dot(norm, lightDirSpot), 0.0);
        vec3 diffuseSpot = diffSpot * intensity * spotLightColor[i];
        vec3 reflectDirSpot = reflect(-lightDirSpot, norm);
        float specSpot = pow(max(dot(viewDir, reflectDirSpot), 0.0), 64);
        vec3 specularSpot = 0.5 * specSpot * intensity * spotLightColor[i];
        totalSpotlight += diffuseSpot + specularSpot;
    }

    vec3 totalLight = ambient + diffuse + specular + totalSpotlight;

    vec3 result = totalLight * texture(texture_diffuse1, TexCoords).rgb;
    FragColor = vec4(result, 1.0);
}
