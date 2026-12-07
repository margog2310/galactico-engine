#ifndef GALACTICO_HPP
#define GALACTICO_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iterator>
#include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

constexpr unsigned int SCR_WIDTH = 800;
constexpr unsigned int SCR_HEIGHT = 600;
class Shader
{
    private:
        void checkCompileErrors(GLuint shader, std::string type);
    public:
        unsigned int _ID;
        unsigned int _vertexShader;
        unsigned int _fragShader;
    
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
        int _w;
        int _h;
        int _nrChannels;
        GLenum  _format;

        Texture() {};
        Texture(const char *texturePath);
} ;

class Render
{
    public:
        Shader  _shaderProgram;

        Render() {};
} ;

// ---- INIT ---- //
GLFWwindow* initWindow();
int initGlad();
void framebufferSizeCallback(GLFWwindow* win, int w, int h);

// ---- RENDER ---- //
void transform();

// ---- INPUT ---- //
void processInput(GLFWwindow* win);

// ---- EXIT ---- //
void cleanup();

#endif