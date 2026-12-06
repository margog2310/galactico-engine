#include "galactico.hpp"

GLFWwindow *win;
extern Shader shaderProgram;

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
// float vertices[] = {
//     // positions          // colors           // texture coords
//     0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
//     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
//     -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
//     -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
// };
float vertices[] = { // cube
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
    0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
    
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
    
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
    0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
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

unsigned int texture_dirt;
unsigned int texture_smiley;
unsigned int VBO; // vertex buffer object
unsigned int VAO; // vertex array object
unsigned int EBO; // element buffer object
    
void generateBuffers()
{
    glGenBuffers(1, &VBO); // generate buffer id
    //glGenBuffers(1, &EBO);
    glGenVertexArrays(1, &VAO); // generate array id
    glBindVertexArray(VAO); // bind to vertex array
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // bind to vertex buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // populate buffer with vertices data
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    // glEnableVertexAttribArray(2);
}

void generateTextures()
{
    glGenTextures(1, &texture_dirt);
    glBindTexture(GL_TEXTURE_2D, texture_dirt);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w1, h1, nrChannels1;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *dataTex1 = stbi_load("../assets/dirt.png", &w1, &h1, &nrChannels1, 0);
    GLenum format;
    if (nrChannels1 == 1)
        format = GL_RED;
    else if (nrChannels1 == 3)
        format = GL_RGB;
    else if (nrChannels1 == 4)
        format = GL_RGBA;
    if (dataTex1)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, format, w1, h1, 0, format, GL_UNSIGNED_BYTE, dataTex1);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
        std::cout << "Failed to load texture. - dirt.png" << std::endl;
    stbi_image_free(dataTex1);
    glGenTextures(1, &texture_smiley);
    glBindTexture(GL_TEXTURE_2D, texture_smiley);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w2, h2, nrChannels2;
    unsigned char *dataTex2 = stbi_load("../assets/smiley.png", &w2, &h2, &nrChannels2, 0);
    if (nrChannels2 == 1)
        format = GL_RED;
    else if (nrChannels2 == 3)
        format = GL_RGB;
    else if (nrChannels2 == 4)
        format = GL_RGBA;
    if (dataTex2)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, format, w2, h2, 0, format, GL_UNSIGNED_BYTE, dataTex2);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
        std::cout << "Failed to load texture. - smiley.png" << std::endl;
    stbi_image_free(dataTex2);
    shaderProgram.use();
    shaderProgram.setInt("texture1", 0);
    shaderProgram.setInt("texture2", 1);
}

void render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // wireframe mode
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture_dirt);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture_smiley);
    shaderProgram.use();
    // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    transform();
    glBindVertexArray(VAO);
    for (int idx {0}; idx < 10; ++idx)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, cubePositions[idx]);
        float angle = glm::radians(5.0f * idx + 1) * glfwGetTime();
        model = glm::rotate(model, angle, glm::vec3(1.0f, 0.3f, 0.5f));
        shaderProgram.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}

void cleanup()
{
    glDeleteProgram(shaderProgram._ID);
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
    generateTextures();
    glEnable(GL_DEPTH_TEST); 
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
        render();
        glfwSwapBuffers(win); // swap colour buffer
        glfwPollEvents(); // check if any events triggered
    }
    cleanup();
    return 0;
}