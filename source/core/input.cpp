#include "galactico.hpp"

void processInput(GLFWwindow* win)
{
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) // esc > exits window
    {
        glfwSetWindowShouldClose(win, true);
        cleanup();
    }
}