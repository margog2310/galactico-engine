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

void Render::processInput(GLFWwindow* win)
{
    _camera._speed = 2.5f * _camera._deltaTime;
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) // esc > exits window
    {
        glfwSetWindowShouldClose(win, true);
        cleanup();
    }
    if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
        _camera._pos += _camera._speed * _camera._direction; // substract direction vector * speed to move forward/backwards
    if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
        _camera._pos -= _camera._speed * _camera._direction;
    if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) // use cross product to get x-axis and move left/right
        _camera._pos -= glm::normalize(glm::cross(_camera._direction, _camera._up)) * _camera._speed;
    if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
        _camera._pos += glm::normalize(glm::cross(_camera._direction, _camera._up)) *_camera._speed;
}