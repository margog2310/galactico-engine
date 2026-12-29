#include "galactico.hpp"

std::shared_ptr<Shader> ResourceManager::loadShader(const std::string& vertexPath, const std::string& fragPath)
{
    const std::string key = vertexPath + "|" + fragPath;
    auto found = _shaders.find(key);
    if (found != _shaders.end())
        return found->second;
    auto shader = std::make_shared<Shader>(vertexPath.c_str(), fragPath.c_str());
    _shaders.emplace(key, shader);
    return shader;
}

std::shared_ptr<Model> ResourceManager::loadModel(const std::string& path)
{
    auto found = _models.find(path);
    if (found != _models.end())
        return found->second;
    std::shared_ptr<Model> model = std::make_shared<Model>(*this, path.c_str());
    _models.emplace(path, model);
    return model;
}

std::shared_ptr<Texture> ResourceManager::loadTexture(const std::string& path, const std::string& type)
{
    const std::string key = std::filesystem::path(path).lexically_normal().string();
    auto found = _textures.find(key);
    if (found != _textures.end())
        return found->second;
    auto texture = std::make_shared<Texture>(path.c_str(), type);
    _textures.emplace(key, texture);
    return texture;
}

void ResourceManager::unloadUnused()
{
    std::erase_if(_shaders, [](const auto& entry)
                    { return entry.second.use_count() == 1; });
    std::erase_if(_models, [](const auto& entry)
                    { return entry.second.use_count() == 1; });
    std::erase_if(_textures, [](const auto& entry)
                    { return entry.second.use_count() == 1; });
}