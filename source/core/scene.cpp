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