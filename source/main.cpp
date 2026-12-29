#include "galactico.hpp"

GLFWwindow *win;

void cleanup()
{
    glfwDestroyWindow(win);
    glfwTerminate();
}

int main()
{
    std::cout << "Galactico is starting..." << std::endl;
    
    win = initWindow();
    initGlad();
    stbi_set_flip_vertically_on_load(true);
    
    ResourceManager resources;
    Render render;
    Scene scene("Main Scene");
    float lastFrame = 0.0f;
    
    render.init(resources);
    render.generateTextures();
    glfwSetWindowUserPointer(win, &render._camera); // associates camera obj w win ptr
    scene.init(resources);
    while (!glfwWindowShouldClose(win))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        scene.processInput(win);
        scene.update(deltaTime);
        scene.render(render);
        glfwSwapBuffers(win); // swap colour buffer
        glfwPollEvents(); // check if any events triggered
    }
    resources.unloadUnused();
    cleanup();
    return 0;
}