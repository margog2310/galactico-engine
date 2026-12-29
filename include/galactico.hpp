#ifndef GALACTICO_HPP
#define GALACTICO_HPP

#include <filesystem>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <iterator>
#include <cmath>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "texture.hpp"
#include "light.hpp"
#include "camera.hpp"
#include "shader.hpp"
#include "mesh.hpp"
#include "model.hpp"
#include "entity.hpp"
#include "scene.hpp"
#include "resource_manager.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#define MAX_BONE_INFLUENCE 4
constexpr unsigned int SCR_WIDTH = 800;
constexpr unsigned int SCR_HEIGHT = 600;
struct Material {
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float shininess;
};

class FileSystem
{
    public:
        static std::string getPath(const std::string& path)
        {
            return (std::filesystem::current_path() / "../assets" / path).lexically_normal().string();
        }
};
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
        DirectionalLight   _dirLight;
        PointLight   _pointLight;
        SpotLight   _spotLight;
        Model _model;
        std::unordered_map<std::string, std::unique_ptr<Texture>> _textures;

        Render() {};
        ~Render();
        void init(ResourceManager& resources);
        void generateBuffers();
        void generateTextures();
        void camera();
        void light(glm::vec3 position);
        void render();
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