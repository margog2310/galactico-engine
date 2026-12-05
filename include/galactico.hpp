#ifndef GALACTICO_HPP
#define GALACTICO_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

// ---- INIT ---- //
GLFWwindow* initWindow();
int initGlad();
void framebufferSizeCallback(GLFWwindow* win, int w, int h);

// ---- INPUT ---- //
void processInput(GLFWwindow* win);

// ---- EXIT ---- //
void cleanup();

#endif