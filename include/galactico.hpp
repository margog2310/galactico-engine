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
class Shader
{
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