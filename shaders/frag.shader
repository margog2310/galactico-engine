#version 330 core
out vec4 FragColor;

in vec3 ourColor;
// in vec2 texCoord;

//uniform vec4 ourColor;
// uniform sampler2D dirt;
// uniform sampler2D smiley;
uniform vec3 objectColor;
uniform vec3 lightColor;

void main()
{
    //FragColor = vec4(ourColor, 1.0);
    //FragColor = texture(ourTex, texCoord) * vec4(ourColor, 1.0);
    //FragColor = mix(texture(dirt, texCoord), texture(smiley, texCoord), 0.5), 1.0;
    FragColor = vec4(lightColor * objectColor, 1.0);
} 