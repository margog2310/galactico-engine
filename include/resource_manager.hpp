#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include <iterator>

class Shader;
class Texture;
class Model;

class ResourceManager
{
    private:
        std::unordered_map<std::string, std::shared_ptr<Shader>> _shaders;
        std::unordered_map<std::string, std::shared_ptr<Texture>> _textures;
        std::unordered_map<std::string, std::shared_ptr<Model>> _models; 
    public:
        std::shared_ptr<Shader> loadShader(const std::string& vertexPath, const std::string& fragmentPath);
        std::shared_ptr<Texture> loadTexture(const std::string& path, const std::string& type);
        std::shared_ptr<Model> loadModel(const std::string& path);
        void unloadUnused();
} ;

#endif