#ifndef RENDER_HPP
#define RENDER_HPP

#include <unordered_map>
#include <string>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Texture;
class Shader;
class DirectionalLight;
class PointLight;
class SpotLight;
class Model;
class ResourceManager;

class Render
{
    public:
        unsigned int _VBO{0};
        unsigned int _VAO{0};
        unsigned int _EBO{0};
        unsigned int _lightVAO{0};
        Shader  _shaderProgram;
        Shader  _lightShaderProgram;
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
        void shutdown();
} ;

#endif