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
    float dt = _camera._deltaTime;
    glm::vec3 acceleration {0.0f};
    glm::vec3 forward = _camera._direction;
    glm::vec3 right = glm::normalize(glm::cross(_camera._direction, _camera._up));
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) // esc > exits window
    {
        glfwSetWindowShouldClose(win, true);
        cleanup();
    }
    if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)
        acceleration += forward; // substract direction vector * speed to move forward/backwards
    if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)
        acceleration -= forward;
    if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS) // use cross product to get x-axis and move left/right
        acceleration -= right;
    if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)
        acceleration += right;
    _camera._velocity += acceleration * _camera._acceleration * dt;
    if (glm::length(_camera._velocity) > _camera._maxSpeed) // clamp max velocity
        _camera._velocity = glm::normalize(_camera._velocity * _camera._maxSpeed);
    if (glm::length(acceleration) == 0.0f) // damping when no movement
        _camera._velocity *= std::exp(-_camera._damping * dt);
    _camera._pos += _camera._velocity * dt;
}