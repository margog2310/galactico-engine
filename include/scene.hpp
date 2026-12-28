#ifndef SCENE_HPP
#define SCENE_HPP

#include <string>

class Entity;
class Render;
class Scene
{
    private:
        std::string _name;
        std::vector<std::unique_ptr<Entity>> _entities;

    public:
        Scene(std::string name): _name(name) {};
        ~Scene() {};
        Entity* createEntity(std::string name);
        Entity& getEntity(std::uint32_t _id);
        void removeEntity(std::uint32_t _id);
        std::vector<std::unique_ptr<Entity>>& getEntities() { return _entities; };

        void init();
        void update(float deltaTime);
        void render(Render& renderer);
} ;

#endif