#include "galactico.hpp"

float vertices[] = {
    // positions          // normals           // texture coords
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
};
// unsigned int indices[] = {
//     0, 1, 3,   // first triangle
//     1, 2, 3    // second triangle
// }; 
glm::vec3 cubePositions[] = {
    glm::vec3( 0.0f,  0.0f,  0.0f), 
    glm::vec3( 2.0f,  5.0f, -15.0f), 
    glm::vec3(-1.5f, -2.2f, -2.5f),  
    glm::vec3(-3.8f, -2.0f, -12.3f),  
    glm::vec3( 2.4f, -0.4f, -3.5f),  
    glm::vec3(-1.7f,  3.0f, -7.5f),  
    glm::vec3( 1.3f, -2.0f, -2.5f),  
    glm::vec3( 1.5f,  2.0f, -2.5f), 
    glm::vec3( 1.5f,  0.2f, -1.5f), 
    glm::vec3(-1.3f,  1.0f, -1.5f)  
};

glm::vec3 colors[] = {
    glm::vec3(0.1f, 0.0f, 0.0f),   // Dark Red
    glm::vec3(0.0f, 0.1f, 0.0f),   // Dark Green
    glm::vec3(0.0f, 0.0f, 0.1f),   // Dark Blue
    glm::vec3(0.1f, 0.1f, 0.0f),   // Dark Yellow
    glm::vec3(0.1f, 0.0f, 0.1f),   // Dark Magenta
    glm::vec3(0.0f, 0.1f, 0.1f),   // Dark Cyan
    glm::vec3(0.1f, 0.05f, 0.0f),  // Dark Orange
    glm::vec3(0.05f, 0.0f, 0.05f), // Dark Purple
    glm::vec3(0.1f, 0.07f, 0.08f), // Dark Pink
    glm::vec3(0.05f, 0.05f, 0.05f) // Dark Grey
};

Material materials[10] = {
    // 1. Emerald
    {
        glm::vec3(0.0215f, 0.1745f, 0.0215f),
        glm::vec3(0.07568f, 0.61424f, 0.07568f),
        glm::vec3(0.633f, 0.727811f, 0.633f),
        76.8f
    },
    // 2. Gold
    {
        glm::vec3(0.24725f, 0.1995f, 0.0745f),
        glm::vec3(0.75164f, 0.60648f, 0.22648f),
        glm::vec3(0.628281f, 0.555802f, 0.366065f),
        51.2f
    },
    // 3. Silver
    {
        glm::vec3(0.19225f, 0.19225f, 0.19225f),
        glm::vec3(0.50754f, 0.50754f, 0.50754f),
        glm::vec3(0.508273f, 0.508273f, 0.508273f),
        51.2f
    },
    // 4. Ruby
    {
        glm::vec3(0.1745f, 0.01175f, 0.01175f),
        glm::vec3(0.61424f, 0.04136f, 0.04136f),
        glm::vec3(0.727811f, 0.626959f, 0.626959f),
        76.8f
    },
    // 5. Bronze
    {
        glm::vec3(0.2125f, 0.1275f, 0.054f),
        glm::vec3(0.714f, 0.4284f, 0.18144f),
        glm::vec3(0.393548f, 0.271906f, 0.166721f),
        25.6f
    },
    // 6. Jade
    {
        glm::vec3(0.135f, 0.2225f, 0.1575f),
        glm::vec3(0.54f, 0.89f, 0.63f),
        glm::vec3(0.316228f, 0.316228f, 0.316228f),
        12.8f
    },
    // 7. Obsidian
    {
        glm::vec3(0.05375f, 0.05f, 0.06625f),
        glm::vec3(0.18275f, 0.17f, 0.22525f),
        glm::vec3(0.332741f, 0.328634f, 0.346435f),
        38.4f
    },
    // 8. Pearl
    {
        glm::vec3(0.25f, 0.20725f, 0.20725f),
        glm::vec3(1.0f, 0.829f, 0.829f),
        glm::vec3(0.296648f, 0.296648f, 0.296648f),
        11.264f
    },
    // 9. Cyan Plastic
    {
        glm::vec3(0.0f, 0.1f, 0.06f),
        glm::vec3(0.0f, 0.509803f, 0.509803f),
        glm::vec3(0.501961f, 0.501961f, 0.501961f),
        32.0f
    },
    // 10. Red Plastic
    {
        glm::vec3(0.3f, 0.0f, 0.0f),
        glm::vec3(0.6f, 0.0f, 0.0f),
        glm::vec3(0.8f, 0.6f, 0.6f),
        32.0f
    }
};

void Render::initShaders()
{
    _shaderProgram = Shader("../shaders/vertex.shader", "../shaders/frag.shader");
    _lightShaderProgram = Shader("../shaders/light.vshader", "../shaders/light.fshader");
}

void Render::generateBuffers()
{
    glGenBuffers(1, &_VBO); // generate buffer id
    //glGenBuffers(1, &_EBO);
    glGenVertexArrays(1, &_VAO); // generate array id
    glBindVertexArray(_VAO); // bind to vertex array
    glBindBuffer(GL_ARRAY_BUFFER, _VBO); // bind to vertex buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // populate buffer with vertices data
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glGenVertexArrays(1, &_lightVAO);
    glBindVertexArray(_lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void Render::generateTextures()
{
    Light flashlight {
        glm::vec3(1.0f, 1.0f, 1.0f),
        _camera._pos, // pos
        _camera._direction, // dir
        glm::cos(glm::radians(12.5f)), // cut off
        glm::cos(glm::radians(17.5f)), // outer cut off
        glm::vec3{0.15f, 0.15f, 0.15f}, // ambient
        glm::vec3{1.0f, 1.0f, 1.0f}, // diffuse
        glm::vec3{1.0f, 1.0f, 1.0f}, // specular
        1.0f, // const
        0.09f, // linear
        0.032f // quad
    };
    Light spotlight {
        glm::vec3(1.0f, 1.0f, 1.0f),       // color
        glm::vec3{0.0f, 5.0f, 0.0f},       // pos
        glm::vec3{0.0f, -1.0f, 0.0f},      // dir
        glm::cos(glm::radians(20.0f)),     // cut off
        glm::cos(glm::radians(27.5f)),     // outer cut off
        glm::vec3{0.15f, 0.15f, 0.15f},    // ambient
        glm::vec3{1.0f, 1.0f, 1.0f},       // diffuse
        glm::vec3{1.0f, 1.0f, 1.0f},       // specular
        1.0f,                              // const
        0.09f,                             // linear
        0.032f                             // quad
    };

    _light = flashlight;
    _light = spotlight;
    _textures["diffuse_map"] = std::make_unique<Texture>("../assets/diffuse_map.png");
    _textures["specular_map"] = std::make_unique<Texture>("../assets/specular_map.png");
    _textures["emission_map"] = std::make_unique<Texture>("../assets/emission_map.png");
    _shaderProgram.use();
    _shaderProgram.setInt("material.diffuse", _textures["diffuse_map"]->_regID);
    _shaderProgram.setInt("material.specular", _textures["specular_map"]->_regID);
    _shaderProgram.setInt("material.emission", _textures["emission_map"]->_regID);
    _shaderProgram.setVec3("light.color", _light.color);
    _shaderProgram.setVec3("light.position", _light.position);
    _shaderProgram.setVec3("light.direction", _light.direction);
    _shaderProgram.setVec3("viewPos", _camera._pos);
    _shaderProgram.setVec3("light.ambient", _light.ambient);
    _shaderProgram.setVec3("light.diffuse", _light.diffuse); // spotlight
    _shaderProgram.setVec3("light.specular", _light.specular);
    _shaderProgram.setFloat("light.constant", _light.constant);
    _shaderProgram.setFloat("light.linear", _light.linear);
    _shaderProgram.setFloat("light.quadratic", _light.quadratic); 
    _lightShaderProgram.use();
    _lightShaderProgram.setVec3("lightColor", _light.color);
}

void Render::camera()
{
    _camera.update(_shaderProgram);
    _shaderProgram.setMat4("projection", _camera._projection);
}

void Render::light()
{
    _lightShaderProgram.setMat4("projection", _camera._projection);
    _lightShaderProgram.setMat4("view", _camera._view);
    _camera._model = glm::mat4(1.0f);
    _camera._model = glm::translate(_camera._model, _light.position);
    _camera._model = glm::scale(_camera._model, glm::vec3(0.2f));
    _lightShaderProgram.setMat4("model", _camera._model);
}

void Render::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode
    // _lightPos.x = 1.0f + sin(glfwGetTime()) * 2.0f;
    // _lightPos.y = sin(glfwGetTime() / 2.0f) * 1.0f;
    // _lightPos.z = 0.0f;
    //glm::vec3 target(0.0f, 0.0f, 0.0f);
    //glm::vec3 lightDirection = glm::normalize(target - _lightPos);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _textures["diffuse_map"]->_ID);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, _textures["specular_map"]->_ID);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, _textures["emission_map"]->_ID);
    _shaderProgram.use();
    camera();
    // _light.position = _camera._pos; // for flashlight
    // _light.direction = _camera._direction;
    _shaderProgram.setMat4("view", _camera._view);
    _shaderProgram.setMat4("projection", _camera._projection);
    _shaderProgram.setVec3("light.position", _light.position);
    _shaderProgram.setVec3("light.direction", _light.direction);
    _shaderProgram.setFloat("light.cutOff", _light.cutOff);
    _shaderProgram.setFloat("light.outerCutOff", _light.outerCutOff);
    _shaderProgram.setFloat("material.shininess", 64.0f);
    // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(_VAO);
    for (int idx {0}; idx < 10; ++idx)
    {
        //_shaderProgram.setVec3("objectColor", colors[idx]);
        //_shaderProgram.setVec3("material.ambient", materials[idx].ambient);
        //_shaderProgram.setVec3("material.diffuse", materials[idx].diffuse);
        // _shaderProgram.setVec3("material.specular", materials[idx].specular);
        // _shaderProgram.setFloat("material.shininess", materials[idx].shininess);
        // lightColor.x = sin(glfwGetTime() * 2.0f);
        // lightColor.y = sin(glfwGetTime() * 0.7f);
        // lightColor.z = sin(glfwGetTime() * 1.3f);
        // glm::vec3 diffuseColor = lightColor   * glm::vec3(0.5f); 
        // glm::vec3 ambientColor = diffuseColor * glm::vec3(0.2f); 
        // _shaderProgram.setVec3("light.ambient", ambientColor);
        // _shaderProgram.setVec3("light.diffuse", diffuseColor);
        _camera._model = glm::mat4(1.0f);
        _camera._model = glm::translate(_camera._model, cubePositions[idx]);
        float angle = glm::radians(5.0f * idx + 1) * glfwGetTime();
        _camera._model = glm::rotate(_camera._model, angle, glm::vec3(1.0f, 0.3f, 0.5f));
        _shaderProgram.setMat4("model", _camera._model);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    _lightShaderProgram.use();
    light();
    _lightShaderProgram.setVec3("lightColor", _light.color);
    glBindVertexArray(_lightVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

Render::~Render()
{
    glDeleteProgram(_shaderProgram._ID);
    glDeleteProgram(_lightShaderProgram._ID);
    glDeleteBuffers(1, &_VBO);
    glDeleteVertexArrays(1, &_VAO);
    glDeleteVertexArrays(1, &_lightVAO);
}