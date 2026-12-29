#ifndef SCENE_HPP
#define SCENE_HPP

#include <string>
#include <memory>
#include <vector>
#include <cstdint>

class Entity;
class Render;
class ResourceManager;
class Model;
class Shader;
class Material;

struct Renderable
{
    std::shared_ptr<Model> model;
    std::shared_ptr<Shader> shader;
    std::shared_ptr<Material> material;
} ;
class Scene
{
    private:
        std::string _name;
        Camera _camera;
        std::vector<std::unique_ptr<Entity>> _entities;
        std::vector<Renderable> _renderables;

    public:
        Scene(std::string name): _name(name) {};
        ~Scene() {};
        Camera& getCamera() { return _camera; };
        const Camera& getCamera() const { return _camera; };
        Entity* createEntity(std::string name);
        Entity& getEntity(std::uint32_t _id);
        void removeEntity(std::uint32_t _id);
        std::vector<std::unique_ptr<Entity>>& getEntities() { return _entities; };

        void init(ResourceManager& resources);
        void processInput(GLFWwindow* win, float deltaTime);
        void update(float deltaTime);
        void render(Render& renderer);
} ;

#endif