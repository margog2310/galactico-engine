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

void Render::init(ResourceManager& resources)
{
    _shaderProgram = resources.loadShader("../shaders/vertex.shader", "../shaders/frag.shader");
    _lightShaderProgram = resources.loadShader("../shaders/light.vshader", "../shaders/light.fshader");
    generateBuffers();
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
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

}

void Render::render(const Scene& scene)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    const Camera& camera = scene.getCamera();
    _shaderProgram->use();
    // _light.position = _camera._pos; // for flashlight
    // _light.direction = _camera._direction;
    _shaderProgram->setMat4("view", camera.getViewMatrix());
    _shaderProgram->setMat4("projection", camera.getProjectionMatrix());
    _shaderProgram->setVec3("viewPos", camera._pos);
    for (const auto& entity : scene.getEntities())
    {
        const Renderable* renderable = entity->getRenderable();
        if (!renderable || !renderable->model || !renderable->shader)
            continue ;
        glm::mat4 model = entity->getModelMatrix();	// it's a bit too big for our scene, so scale it down
        renderable->shader->use();
        renderable->shader->setMat4("model", model);
        renderable->shader->setMat4("view", camera.getViewMatrix());
        renderable->shader->setMat4("projection", camera.getProjectionMatrix());
        renderable->model->draw(*renderable->shader);
    }
    _lightShaderProgram->use();
    _lightShaderProgram->setMat4("projection", camera.getProjectionMatrix());
    _lightShaderProgram->setMat4("view", camera.getViewMatrix());
    glBindVertexArray(_lightVAO);
    for (int idx {0}; idx < 4; ++idx)
    {
        // pointLightPositions[idx].x = 1.0f + sin(glfwGetTime() + idx) * 5.0f;
        // pointLightPositions[idx].y = sin(glfwGetTime() / 2.0f + idx) * 5.0f;
        // pointLightPositions[idx].z = 0.0f;
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    // light(_spotLight.position);
    // glDrawArrays(GL_TRIANGLES, 0, 36);
}

void Render::shutdown()
{
    if (_VBO != 0)
        glDeleteBuffers(1, &_VBO);
    if (_VAO != 0)
        glDeleteVertexArrays(1, &_VAO);
    if (_EBO != 0)
        glDeleteBuffers(1, &_EBO);
    if (_lightVAO != 0)
        glDeleteVertexArrays(1, &_lightVAO);
    _VBO = 0;
    _VAO = 0;
    _EBO = 0;
    _lightVAO = 0;
    _shaderProgram.reset();
    _lightShaderProgram.reset();
}