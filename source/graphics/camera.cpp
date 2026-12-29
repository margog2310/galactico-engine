#include "galactico.hpp"

glm::mat4 Camera::getViewMatrix()
{
    return glm::lookAt(_pos, _pos + _direction, _up);
}

glm::mat4 Camera::getProjectionMatrix()
{
    return glm::perspective(glm::radians(_fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
}

void Camera::mouseCallback(double xpos, double ypos)
{
    if (_firstMouse)
    {
        _lastX = xpos;
        _lastY = ypos;
        _firstMouse = false;
    }
    float offsetX = xpos - _lastX;
    float offsetY = _lastY - ypos;
    _lastX = xpos;
    _lastY = ypos;
    const float sensitivity = 0.01f;
    offsetX *= sensitivity;
    offsetY *= sensitivity;
    _yaw += offsetX;
    _pitch += offsetY;
    if (_pitch > 89.0f)
        _pitch = 89.0f;
    if (_pitch < -89.0f)
        _pitch = -89.0f;
}

void Camera::scrollCallback(double offsetX, double offsetY)
{
    (void)offsetX;
    _fov -= (float)offsetY;
    if (_fov < 1.0f)
        _fov = 1.0f;
    if (_fov > 45.0f)
        _fov = 45.0f;
}

void Camera::processInput(GLFWwindow* win, float deltaTime)
{
    float dt = deltaTime;
    glm::vec3 acceleration {0.0f};
    glm::vec3 forward = _direction;
    glm::vec3 right = glm::normalize(glm::cross(_direction, _up));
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
    _velocity += acceleration * _acceleration * dt;
    if (glm::length(_velocity) > _maxSpeed) // clamp max velocity
        _velocity = glm::normalize(_velocity * _maxSpeed);
    if (glm::length(acceleration) == 0.0f) // damping when no movement
        _velocity *= std::exp(-_damping * dt);
    _pos += _velocity * dt;
}

void Camera::update(float deltaTime)
{
    _direction.x = cos(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    _direction.y = sin(glm::radians(_pitch));
    _direction.z = sin(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    _direction = glm::normalize(_direction);
}