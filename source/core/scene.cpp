#include "galactico.hpp"

Entity* Scene::createEntity(std::string name)
{
    auto entity = std::make_unique<Entity>(name);
    Entity* result = entity.get();
    _entities.push_back(std::move(entity)); // move transfer ownership of Entity obj from entity to vector
    return result;
}

Entity& Scene::getEntity(std::uint32_t id)
{
    for (std::size_t idx {0}; idx < _entities.size(); ++idx)
    {
        if (_entities[idx]->getID() == id)
            return *_entities[idx];
    }
    throw std::out_of_range("Entity ID not found.");
}

void Scene::removeEntity(std::uint32_t id)
{
    for (auto it = _entities.begin(); it != _entities.end(); ++it)
    {
        if ((*it)->getID() == id)
        {
            _entities.erase(it);
            return ;
        }
    }
}

void Scene::init(ResourceManager& resources)
{
    Renderable renderable;

    renderable.model = resources.loadModel(FileSystem::getPath("survival-guitar-backpack/obj.flx"));
    renderable.shader = resources.loadShader("../shaders/vertex.shader", "../shaders/frag.shader");
    _renderables.push_back(std::move(renderable));
}

void Scene::processInput(GLFWwindow* win, float deltaTime)
{
    _camera.processInput(win, deltaTime);
}

void Scene::update(float deltaTime)
{
    _camera.update(deltaTime);
    for (const auto& entity : _entities)
        entity->update(deltaTime);
}