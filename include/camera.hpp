#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader;

class Camera
{
    public:
        glm::mat4 _model = glm::mat4(1.0f);
        glm::mat4 _view = glm::mat4(1.0f);
        glm::mat4 _projection = glm::mat4(1.0f);
        glm::vec3 _pos = glm::vec3(0.0f, 0.0f, 3.0f);
        glm::vec3 _direction = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 _up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::vec3 _velocity = glm::vec3(0.0f);
        float _speed {2.5f};
        float _acceleration {5.0f};
        float _maxSpeed {8.0f};
        float _damping {4.0f}; // how quickly camera slows down
        float _lastX {400};
        float _lastY {300};
        float _yaw {-90.0f};
        float _pitch {0.0f};
        float _fov {45.0f};
        bool _firstMouse {true};

        Camera() {};
        glm::mat4 getViewMatrix();
        glm::mat4 getProjectionMatrix();
        void processInput(GLFWwindow* win, float deltaTime);
        void update(float deltaTime);
        void mouseCallback(double xpos, double ypos);
        void scrollCallback(double offsetX, double offsetY);
} ;

#endif