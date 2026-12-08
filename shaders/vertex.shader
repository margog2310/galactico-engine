#version 330 core
layout (location = 0) in vec3 aPos; // location of input var
layout (location = 1) in vec3 aNormal;
//layout (location = 1) in vec2 aTexCoord;

// out vec3 ourColor;
//out vec2 texCoord;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0f));
    Normal = mat3(transpose(inverse(model))) * aNormal; // light responds to cubes rotating
    gl_Position = projection * view * model * vec4(aPos, 1.0f);
    //texCoord = vec2(aTexCoord);
}