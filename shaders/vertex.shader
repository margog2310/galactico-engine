#version 330 core
layout (location = 0) in vec3 aPos; // location of input var
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in vec3 aBitangent;

// out vec3 ourColor;
out vec2 texCoord;
out vec3 Normal;
out vec3 FragPos;
out mat3 TBN;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    mat3 M = mat3(model);
    mat3 normalMatrix = transpose(inverse(M));
    vec3 N = normalize(normalMatrix * aNormal);
    vec3 T = normalize(M * aTangent);
    vec3 B = normalize(M * aBitangent);

    T = normalize(T - dot(T, N) * N);
    B = normalize(B - dot(B, N) * N - dot(B, T) * T);
    TBN = mat3(T, B, N);
    FragPos = vec3(model * vec4(aPos, 1.0f));
    //Normal = mat3(transpose(inverse(model))) * aNormal; // light responds to cubes rotating
    texCoord = vec2(aTexCoord);
    gl_Position = projection * view * model * vec4(aPos, 1.0f);
}