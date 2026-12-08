#version 330 core
// struct Material
// {
//     vec3 ambient;
//     vec3 diffuse;
//     vec3 specular;
//     float shininess;
// } ;
struct Material
{
    sampler2D diffuse;
    sampler2D specular;
    sampler2D emission;
    float shininess;
} ;
struct Light
{
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
} ;
out vec4 FragColor;

// in vec3 ourColor;
in vec2 texCoord;
in vec3 Normal;
in vec3 FragPos;

//uniform vec4 ourColor;
// uniform sampler2D dirt;
// uniform sampler2D smiley;
uniform vec3 objectColor;
uniform vec3 lightColor;
//uniform vec3 lightPos;
uniform vec3 viewPos;
uniform Material material;
uniform Light light;

void main()
{
    //FragColor = vec4(ourColor, 1.0);
    //FragColor = texture(ourTex, texCoord) * vec4(ourColor, 1.0);
    //FragColor = mix(texture(dirt, texCoord), texture(smiley, texCoord), 0.5), 1.0;
    vec3 ambient = light.ambient * vec3(texture(material.diffuse, texCoord)); // ambient and diffuse are the same
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(norm, lightDir), 0.0f);
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, texCoord));  
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm); // find reflection dir (opposite of lightDir)
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = vec3(texture(material.specular, texCoord)) * spec * light.specular;
    vec3 emission = vec3(texture(material.emission, texCoord));  
    float distance = length(light.position - FragPos);
    float attenuation = 1.0f / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    emission *= attenuation;
    FragColor = vec4((ambient + diffuse + specular + emission), 1.0);
} 