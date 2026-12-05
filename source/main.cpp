#include "galactico.hpp"

GLFWwindow *win;

// float vertices[] = {
//     -0.5f, -0.5f, 0.0f,
//      0.5f, -0.5f, 0.0f,
//      0.0f,  0.5f, 0.0f
// };
float vertices[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
};
unsigned int indices[] = {
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};  

unsigned int VBO; // vertex buffer object
unsigned int VAO; // vertex array object
unsigned int EBO; // element buffer object
unsigned int vertexShader;
unsigned int fragShader;
unsigned int shaderProgram;

void createShaders()
{
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    std::ifstream vertexFile("./shaders/vertex.shader");
    std::ifstream fragFile("./shaders/frag.shader");
    std::string vertexShaderSource{std::istreambuf_iterator<char>(vertexFile),
                                    std::istreambuf_iterator<char>()};
    const char *vertexSource = vertexShaderSource.c_str();
    std::string fragShaderSource{std::istreambuf_iterator<char>(fragFile),
                                  std::istreambuf_iterator<char>()};
    const char *fragSource = fragShaderSource.c_str();
    glShaderSource(vertexShader, 1, &vertexSource, NULL); // attach shader source code to shader obj
    glShaderSource(fragShader, 1, &fragSource, NULL);
    glCompileShader(vertexShader);
    glCompileShader(fragShader);
    int  success;
    char infoLog[100000];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success) // check if vertex shader comp is successful
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) 
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
}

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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void render()
{
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    // glDrawArrays(GL_TRIANGLES, 0, 3);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void cleanup()
{
    glDeleteProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragShader);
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
    createShaders();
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