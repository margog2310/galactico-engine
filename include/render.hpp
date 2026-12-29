#ifndef RENDER_HPP
#define RENDER_HPP

#include <memory>
#include <glm/glm.hpp>

class Shader;
class ResourceManager;
class Scene;

class Render
{
    public:
        unsigned int _VBO{0};
        unsigned int _VAO{0};
        unsigned int _EBO{0};
        unsigned int _lightVAO{0};
        std::shared_ptr<Shader>  _shaderProgram;
        std::shared_ptr<Shader>  _lightShaderProgram;

        Render() = default;
        ~Render() { shutdown(); };
        
        void init(ResourceManager& resources);
        void generateBuffers();
        void generateTextures();
        void render(const Scene& scene);
        void shutdown();
} ;

#endif