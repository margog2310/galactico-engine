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
    if (!win)
        return -1;
    if (initGlad() != 0)
        return (cleanup(), -1);
    stbi_set_flip_vertically_on_load(true);
    
    ResourceManager resources;
    Render render;
    Scene scene("Main Scene");
    
    render.init(resources);
    render.generateTextures();
    scene.init(resources);
    glfwSetWindowUserPointer(win, &scene.getCamera()); // associates camera obj w win ptr
    float lastFrame = 0.0f;
    while (!glfwWindowShouldClose(win))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        scene.processInput(win, deltaTime);
        scene.update(deltaTime);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        scene.render(render);
        glfwSwapBuffers(win); // swap colour buffer
        glfwPollEvents(); // check if any events triggered
    }
    render.shutdown();
    resources.unloadUnused();
    cleanup();
    return 0;
}