#version 330 core

#define NR_POINT_LIGHTS 4
const float PI = 3.14159265359;

// struct Material
// {
//     sampler2D diffuse;
//     sampler2D specular;
//     sampler2D emission;
//     float shininess;
//     bool hasDiffuse;
//     bool hasSpecular;
//     bool hasEmission;
// } ;
struct Material
{
    sampler2D albedo;
    sampler2D metallic;
    sampler2D roughness;
    sampler2D ao;
    sampler2D normal;
};
struct DirLight
{
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
} ;
struct PointLight
{
    vec3 color;
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
} ;
struct SpotLight
{
    vec3 color;
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
} ;

out vec4 FragColor;

in vec2 texCoord;
in vec3 Normal;
in vec3 FragPos;
in mat3 TBN;

uniform vec3 viewPos;
uniform Material material;
uniform DirLight dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform sampler2D texture_diffuse1;

float distributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float denom = NdotH2 * (a2 - 1.0) + 1.0;
    return a2 / max(PI * denom * denom, 0.000001);
}

float geometrySchlickGGX(float NdotV, float roughness)
{
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 0.000001);
}

float geometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    return geometrySchlickGGX(NdotV, roughness) * geometrySchlickGGX(NdotL, roughness);
}

vec3 fresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main()
{
    vec3 albedo = texture(material.albedo, texCoord).rgb;
    FragColor = vec4(albedo, 1.0);
    // Your loader currently uses GL_RGB for albedo, not an sRGB internal format.
    // Decode the JPEG here. Remove pow() if you switch the loader to GL_SRGB8.
    // vec3 albedo = pow(texture(material.albedo, texCoord).rgb, vec3(2.2));
    // float metallic = texture(material.metallic, texCoord).r;
    // float roughness = clamp(texture(material.roughness, texCoord).r, 0.04, 1.0);
    // float ao = texture(material.ao, texCoord).r;
    // vec3 albedo = vec3(0.8);
    // float metallic = 0.0;
    // float roughness = 0.65;
    // float ao = 1.0;
    // vec3 tangentNormal = texture(material.normal, texCoord).rgb * 2.0 - 1.0;
    // vec3 N = normalize(Normal)
    // Normal = N;
    // //vec3 N = normalize(TBN * tangentNormal);
    // vec3 V = normalize(viewPos - FragPos);
    // vec3 F0 = mix(vec3(0.04), albedo, metallic);
    // vec3 Lo = vec3(0.0);
    // for (int i = 0; i < NR_POINT_LIGHTS; ++i)
    // {
    //     vec3 toLight = pointLights[i].position - FragPos;
    //     float distance = length(toLight);
    //     vec3 L = normalize(toLight);
    //     vec3 H = normalize(V + L);
    //     float attenuation = 1.0 / (pointLights[i].constant + pointLights[i].linear * distance
    //                                 + pointLights[i].quadratic * distance * distance);
    //     vec3 radiance = pointLights[i].color * pointLights[i].diffuse * attenuation;

    //     float NdotL = max(dot(N, L), 0.0);
    //     float NdotV = max(dot(N, V), 0.0);
    //     float D = distributionGGX(N, H, roughness);
    //     float G = geometrySmith(N, V, L, roughness);
    //     vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);
    //     vec3 specular = (D * G * F) / max(4.0 * NdotV * NdotL, 0.001);
    //     vec3 kS = F;
    //     vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);
    //     Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    // }

    // vec3 color = vec3(0.03) * albedo * ao + Lo;
    // // Tone-map and convert linear color for the display.
    // color = color / (color + vec3(1.0));
    // color = pow(color, vec3(1.0 / 2.2));
    // FragColor = vec4(color, 1.0);
}

// vec3 calcDirLight(DirLight light, vec3 normal, vec3 viewDir);
// vec3 calcPointLight(PointLight light, vec3 normal, vec3 FragPos, vec3 viewDir);
// vec3 calcSpotLight(SpotLight light, vec3 normal, vec3 FragPos, vec3 viewDir);

// vec3 getDiffuse()
// {
//     if (material.hasDiffuse)
//         return vec3(texture(material.diffuse, texCoord));
//     return vec3(1.0f);
// }

// vec3 getSpecular()
// {
//     if (material.hasSpecular)
//         return vec3(texture(material.specular, texCoord));
//     return vec3(0.0f);
// }

// void main()
// {
//     vec3 norm = normalize(Normal);
//     vec3 viewDir = normalize(viewPos - FragPos);
//     vec3 result = vec3(0.0f);
//     result += calcDirLight(dirLight, norm, viewDir);
//     for (int i = 0; i < NR_POINT_LIGHTS; ++i)
//         result += calcPointLight(pointLights[i], norm, FragPos, viewDir);
//     result += calcSpotLight(spotLight, norm, FragPos, viewDir);
//     if (material.hasEmission)
//         result += vec3(texture(material.emission, texCoord));
//     FragColor = vec4(result, 1.0);
// } 

// vec3 calcDirLight(DirLight light, vec3 normal, vec3 viewDir)
// {
//     vec3 lightDir = normalize(-light.direction);
//     float diff = max(dot(normal, lightDir), 0.0);
//     vec3 reflectDir = reflect(-lightDir, normal);
//     float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
//     vec3 ambient = light.ambient * getDiffuse();
//     vec3 diffuse = light.diffuse * getDiffuse();
//     vec3 specular = light.specular * spec * getSpecular();
//     return ambient + diffuse + specular;
// }

// vec3 calcPointLight(PointLight light, vec3 normal, vec3 FragPos, vec3 viewDir)
// {
//     vec3 lightDir = normalize(light.position - FragPos);
//     float diff = max(dot(normal, lightDir), 0.0);
//     vec3 reflectDir = reflect(-lightDir, normal);
//     float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
//     float distance = length(light.position - FragPos);
//     float attenuation = 1.0f / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
//     vec3 ambient = light.ambient * getDiffuse() * light.color;
//     vec3 diffuse = light.diffuse * diff * getDiffuse() * light.color;
//     vec3 specular = light.specular * spec * getSpecular() * light.color;
//     ambient *= attenuation;
//     diffuse *= attenuation;
//     specular *= attenuation;
//     return ambient + diffuse + specular;
// }

// vec3 calcSpotLight(SpotLight light, vec3 normal, vec3 FragPos, vec3 viewDir)
// {
//     vec3 lightDir = normalize(light.position - FragPos);
//     vec3 spotDir = normalize(-light.direction);
//     vec3 reflectDir = reflect(-lightDir, normal);
//     float diff = max(dot(normal, lightDir), 0.0f);
//     float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
//     float theta = dot(lightDir, spotDir);
//     float epsilon = light.cutOff - light.outerCutOff;
//     float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
//     float distance = length(light.position - FragPos);
//     float attenuation = 1.0f / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
//     vec3 ambient = light.ambient * getDiffuse() * light.color;
//     vec3 diffuse = light.diffuse * diff * getDiffuse() * light.color;
//     vec3 specular = light.specular * spec * getSpecular() * light.color;
//     diffuse *= attenuation * intensity;
//     specular *= attenuation * intensity;
//     return ambient + diffuse + specular;
// }