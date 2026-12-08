#version 330 core
out vec4 FragColor;

// in vec3 ourColor;
// in vec2 texCoord;
in vec3 Normal;
in vec3 FragPos;

//uniform vec4 ourColor;
// uniform sampler2D dirt;
// uniform sampler2D smiley;
uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;

void main()
{
    //FragColor = vec4(ourColor, 1.0);
    //FragColor = texture(ourTex, texCoord) * vec4(ourColor, 1.0);
    //FragColor = mix(texture(dirt, texCoord), texture(smiley, texCoord), 0.5), 1.0;
    float ambientStrength = 0.1f;
    vec3 ambient = ambientStrength * lightColor;
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0f);
    vec3 diffuse = diff * lightColor;  
    float specularStrength = 0.5f;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm); // find reflection dir (opposite of lightDir)
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;  
    FragColor = vec4((ambient + diffuse + specular) * objectColor, 1.0);
} 