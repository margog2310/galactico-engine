#include "galactico.hpp"

void mouseCallbackUtil(GLFWwindow *win, double xpos, double ypos)
{
    Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(win)); // retrieve camera obj from win ptr
    camera->mouseCallback(xpos, ypos);
}

void scrollCallbackUtil(GLFWwindow *win, double offsetX, double offsetY)
{
    Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(win));
    camera->scrollCallback(offsetX, offsetY);
}
