#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 texCoord;

//uniform vec4 ourColor;
uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
    //FragColor = vec4(ourColor, 1.0);
    //FragColor = texture(ourTex, texCoord) * vec4(ourColor, 1.0);
    FragColor = mix(texture(texture1, texCoord), texture(texture2, texCoord), 0.5);
} 