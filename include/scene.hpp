#ifndef SCENE_HPP
#define SCENE_HPP

#include "camera.hpp"

#include <string>
#include <memory>
#include <vector>
#include <cstdint>

struct GLFWwindow;
class Entity;
class Render;
class ResourceManager;
class Model;
class Shader;
class Material;

class Scene
{
    private:
        std::string _name;
        Camera _camera;
        std::vector<std::unique_ptr<Entity>> _entities;

    public:
        Scene(std::string name): _name(name) {};
        ~Scene() {};
        Camera& getCamera() { return _camera; };
        const Camera& getCamera() const { return _camera; };
        Entity* createEntity(std::string name);
        Entity& getEntity(std::uint32_t _id);
        void removeEntity(std::uint32_t _id);
        const std::vector<std::unique_ptr<Entity>>& getEntities() const { return _entities; };

        void init(ResourceManager& resources);
        void processInput(GLFWwindow* win, float deltaTime);
        void update(float deltaTime);
        void render(Render& renderer);
} ;

#endif