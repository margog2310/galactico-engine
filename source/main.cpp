#include "galactico.hpp"

GLFWwindow *win;

void cleanup()
{
    glfwDestroyWindow(win);
    glfwTerminate();
}

void init(Render &render)
{
    win = initWindow();
    initGlad();
    stbi_set_flip_vertically_on_load(true);
    render.initShaders();
    render.generateBuffers();
    render.generateTextures();
    glfwSetWindowUserPointer(win, &render._camera); // associates camera obj w win ptr
    glEnable(GL_DEPTH_TEST); 
    glDisable(GL_CULL_FACE);
}

int main()
{
    std::cout << "Galactico is starting..." << std::endl;

    Entity cube("cube");
    Entity cone("cone");
    Entity block("block");

    std::cout << cube << std::endl
                << cone << std::endl
                << block << std::endl;

    // Render render;
    // init(render);
    // while (!glfwWindowShouldClose(win))
    // {
    //     render.processInput(win);
    //     // rendering
    //     //glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // configure screen color (state - setting)
    //     glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    //     render.render();
    //     glfwSwapBuffers(win); // swap colour buffer
    //     glfwPollEvents(); // check if any events triggered
    // }
    // cleanup();
    return 0;
}