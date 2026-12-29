#include "galactico.hpp"

std::shared_ptr<Model> ResourceManager::loadModel(const std::string& path)
{
    auto found = _models.find(path);
    if (found != _models.end())
        return found->second;
    auto model = std::make_shared<Model>(path.c_str());
    _models.emplace(path, model);
    return model;
}