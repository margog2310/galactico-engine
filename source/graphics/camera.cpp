#include "galactico.hpp"

void Camera::update(Shader &shaderProgram)
{
    _view = glm::lookAt(_pos, _pos + _direction, _up);
    int viewLoc = glGetUniformLocation(shaderProgram._ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(_view));
    int projectionLoc = glGetUniformLocation(shaderProgram._ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(_projection));
    float currentFrame = glfwGetTime();
    _deltaTime = currentFrame - _lastFrame;
    _lastFrame = currentFrame;
}