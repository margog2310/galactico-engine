#include "galactico.hpp"

GLFWwindow *win;
Shader shaderProgram;

// float vertices[] = { // single triangle
//      0.5f, -0.5f, 0.0f,
//      0.0f,  0.5f, 0.0f
// };
// float vertices[] = { // two triangles/rectangle
//     -0.5f, -0.5f, 0.0f,
//      0.5f,  0.5f, 0.0f,  // top right
//      0.5f, -0.5f, 0.0f,  // bottom right
//     -0.5f, -0.5f, 0.0f,  // bottom left
//     -0.5f,  0.5f, 0.0f   // top left 
// };
float vertices[] = {
    // positions          // colours
    // 0 - bottom right
     0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,
    // 1 - bottom left
    -0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,
    // 2 - top left
    -0.5f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,
    // 3 - top right
     0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f
};
unsigned int indices[] = {
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};  

unsigned int VBO; // vertex buffer object
unsigned int VAO; // vertex array object
unsigned int EBO; // element buffer object

void generateBuffers()
{
    glGenBuffers(1, &VBO); // generate buffer id
    glGenBuffers(1, &EBO);
    glGenVertexArrays(1, &VAO); // generate array id
    glBindVertexArray(VAO); // bind to vertex array
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // bind to vertex buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // populate buffer with vertices data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void render()
{
    // change color every frame
    shaderProgram.use();
    // float timeValue = glfwGetTime();
    // float greenValue = (std::sin(timeValue) / 2.0f) + 0.5f;
    // int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
    // glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);
    glBindVertexArray(VAO);
    // glDrawArrays(GL_TRIANGLES, 0, 3);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void cleanup()
{
    glDeleteProgram(shaderProgram._ID);
    glDeleteShader(shaderProgram._vertexShader);
    glDeleteShader(shaderProgram._fragShader);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    glfwDestroyWindow(win);
    glfwTerminate();
}

void init()
{
    win = initWindow();
    initGlad();
    generateBuffers();
    shaderProgram = Shader("../shaders/vertex.shader", "../shaders/frag.shader");
}

int main()
{
    std::cout << "Galactico is starting..." << std::endl;
    
    init();
    while (!glfwWindowShouldClose(win))
    {
        processInput(win);
        // rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // configure screen color (state - setting)
        glClear(GL_COLOR_BUFFER_BIT); // change screen color (state - using)
        render();
        glfwSwapBuffers(win); // swap colour buffer
        glfwPollEvents(); // check if any events triggered
    }
    cleanup();
    return 0;
}