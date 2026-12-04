#include "galactico.hpp"

int main()
{
    std::cout << "Galactico is starting..." << std::endl;
    
    GLFWwindow *win = initWindow();
    initGlad();
    while (!glfwWindowShouldClose(win))
    {
        processInput(win);
        // rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // configure screen color (state - setting)
        glClear(GL_COLOR_BUFFER_BIT); // change screen color (state - using)

        glfwSwapBuffers(win); // swap colour buffer
        glfwPollEvents(); // check if any events triggered
    }
    glfwDestroyWindow(win);
    glfwTerminate();
    return 0;
}