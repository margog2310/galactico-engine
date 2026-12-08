#include "galactico.hpp"

float vertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // glEnableVertexAttribArray(2);
    glGenVertexArrays(1, &_lightVAO);
    glBindVertexArray(_lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void Render::generateTextures()
{
    // _textures["dirt"] = std::make_unique<Texture>("../assets/dirt.png"); // store on heap and transfer ownership avoiding copying
    // _textures["smiley"] = std::make_unique<Texture>("../assets/smiley.png");
    _shaderProgram.use();
    // _shaderProgram.setInt("dirt", 0);
    // _shaderProgram.setInt("smiley", 1);
    _shaderProgram.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
    _shaderProgram.setVec3("lightPos", _lightPos);
    _shaderProgram.setVec3("viewPos", _camera._pos);
    _lightShaderProgram.use();
    _lightShaderProgram.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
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
    _camera._model = glm::translate(_camera._model, _lightPos);
    _camera._model = glm::scale(_camera._model, glm::vec3(0.2f));
    _lightShaderProgram.setMat4("model", _camera._model);
}

void Render::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode
    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, _textures["dirt"]->_ID);
    // glActiveTexture(GL_TEXTURE1);
    // glBindTexture(GL_TEXTURE_2D, _textures["smiley"]->_ID);
    _shaderProgram.use();
    camera();
    _shaderProgram.setMat4("view", _camera._view);
    _shaderProgram.setMat4("projection", _camera._projection);
    _shaderProgram.setVec3("lightPos", _lightPos);  
    //_shaderProgram.setVec3("lightColor", _lightColor);
    // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(_VAO);
    for (int idx {0}; idx < 10; ++idx)
    {
        _shaderProgram.setVec3("objectColor", colors[idx]);
        _camera._model = glm::mat4(1.0f);
        _camera._model = glm::translate(_camera._model, cubePositions[idx]);
        float angle = glm::radians(5.0f * idx + 1) * glfwGetTime();
        _camera._model = glm::rotate(_camera._model, angle, glm::vec3(1.0f, 0.3f, 0.5f));
        _shaderProgram.setMat4("model", _camera._model);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    _lightPos.x = 1.0f + sin(glfwGetTime()) * 2.0f;
    _lightPos.y = sin(glfwGetTime() / 2.0f) * 1.0f;
    _lightShaderProgram.use();
    light();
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