#ifndef GALACTICO_HPP
#define GALACTICO_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iterator>
#include <cmath>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

constexpr unsigned int SCR_WIDTH = 800;
constexpr unsigned int SCR_HEIGHT = 600;
struct Material {
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
};

struct Light {
    glm::vec3 color;
    glm::vec3 position;
    glm::vec3 direction;
    float cutOff;
    float outerCutOff;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float constant;
    float linear;
    float quadratic;
} ;
class Shader
{
    private:
        void checkCompileErrors(GLuint shader, std::string type);
    public:
        unsigned int _ID{0};
        unsigned int _vertexShader{0};
        unsigned int _fragShader{0};
    
        Shader() {};
        Shader(const char* vertexPath, const char* fragmentPath);
        void use();
        void setBool(const std::string &name, bool value) const;  
        void setInt(const std::string &name, int value) const;   
        void setFloat(const std::string &name, float value) const;
        void setVec2(const std::string &name, const glm::vec2 &value) const;
        void setVec2(const std::string &name, float x, float y) const;
        void setVec3(const std::string &name, const glm::vec3 &value) const;
        void setVec3(const std::string &name, float x, float y, float z) const;
        void setVec4(const std::string &name, const glm::vec4 &value) const;
        void setVec4(const std::string &name, float x, float y, float z, float w) const;
        void setMat2(const std::string &name, const glm::mat2 &mat) const;
        void setMat3(const std::string &name, const glm::mat3 &mat) const;
        void setMat4(const std::string &name, const glm::mat4 &mat) const;
} ;

class Texture
{
    public:
        unsigned int _ID;
        int _regID;
        int _w;
        int _h;
        int _nrChannels;
        GLenum  _format;

        Texture() {};
        Texture(const char *texturePath);
        int generateRegID();
} ;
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
        float _deltaTime {0.0f};
        float _maxSpeed {8.0f};
        float _damping {4.0f}; // how quickly camera slows down
        float _lastFrame {0.0f};
        float _lastX {400};
        float _lastY {300};
        float _yaw {-90.0f};
        float _pitch {0.0f};
        float _fov {45.0f};
        bool _firstMouse {true};

        Camera() { _lastFrame = glfwGetTime(); };
        glm::mat4 getViewMatrix();
        void update(Shader &shaderProgram);
        void mouseCallback(double xpos, double ypos);
        void scrollCallback(double offsetX, double offsetY);
} ;
class Render
{
    public:
        unsigned int _VBO{0};
        unsigned int _VAO{0};
        unsigned int _EBO{0};
        unsigned int _lightVAO{0};
        Shader  _shaderProgram;
        Shader  _lightShaderProgram;
        Camera  _camera;
        Light   _light;
        std::unordered_map<std::string, std::unique_ptr<Texture>> _textures;

        Render() {};
        ~Render();
        void initShaders();
        void generateBuffers();
        void generateTextures();
        void camera();
        void light();
        void render();
        void processInput(GLFWwindow *win);
} ;

// ---- INIT ---- //
GLFWwindow* initWindow();
int initGlad();
void framebufferSizeCallback(GLFWwindow* win, int w, int h);

// ---- INPUT ---- //
void mouseCallbackUtil(GLFWwindow *win, double xpos, double ypos);
void scrollCallbackUtil(GLFWwindow *win, double offsetX, double offsetY);

// ---- EXIT ---- //
void cleanup();

#endif