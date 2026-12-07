#include "galactico.hpp"
// callback func for resizing viewport when win is resized
void framebufferSizeCallback(GLFWwindow* win, int w, int h)
{
    (void)win;
    glViewport(0, 0, w, h); // set size of rendering window
}

int initGlad()
{
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialise GLAD." << std::endl;
        return -1;
    }
    return 0;
}

GLFWwindow* initWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* win = glfwCreateWindow(800, 600, "Galactico", NULL, NULL);
    if (!win)
    {
        std::cout << "Failed to create window." << std::endl;
        glfwTerminate();
        return nullptr;
    }
    glfwMakeContextCurrent(win); // make context of win main context of curr thread
    glfwSetFramebufferSizeCallback(win, framebufferSizeCallback);
    glfwSetCursorPosCallback(win, mouseCallbackUtil);
    glfwSetScrollCallback(win, scrollCallbackUtil);
    glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED); // cursor is invisible and stays within window
    return win;
}