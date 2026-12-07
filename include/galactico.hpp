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
        unsigned int _VBO{0};
        unsigned int _VAO{0};
        unsigned int _EBO{0};
        Shader  _shaderProgram;
        std::unordered_map<std::string, std::unique_ptr<Texture>> _textures;
        glm::mat4 _model = glm::mat4(1.0f);
        glm::mat4 _view = glm::mat4(1.0f);
        glm::mat4 _projection = glm::mat4(1.0f);

        Render() {};
        ~Render();
        void initShaders();
        void generateBuffers();
        void generateTextures();
        void transform();
        void render();
} ;

// ---- INIT ---- //
GLFWwindow* initWindow();
int initGlad();
void framebufferSizeCallback(GLFWwindow* win, int w, int h);

// ---- INPUT ---- //
void processInput(GLFWwindow* win);

// ---- EXIT ---- //
void cleanup();

#endif