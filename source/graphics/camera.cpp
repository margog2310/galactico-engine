#include "galactico.hpp"

glm::mat4 Camera::getViewMatrix()
{
    return glm::lookAt(_pos, _pos + _direction, _up);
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

void Camera::update(Shader &shaderProgram)
{
    float currentFrame = glfwGetTime();
    _deltaTime = currentFrame - _lastFrame;
    _lastFrame = currentFrame;
    _direction.x = cos(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    _direction.y = sin(glm::radians(_pitch));
    _direction.z = sin(glm::radians(_yaw)) * cos(glm::radians(_pitch));
    _direction = glm::normalize(_direction);
    _view = getViewMatrix();
    _projection = glm::perspective(glm::radians(_fov), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
    int viewLoc = glGetUniformLocation(shaderProgram._ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(_view));
    int projectionLoc = glGetUniformLocation(shaderProgram._ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(_projection));
}