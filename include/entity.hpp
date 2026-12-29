#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <cstdint>
#include <string>
#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Model;
class Shader;
class Material;
std::uint32_t generateEntityID();

struct Renderable
{
    std::shared_ptr<Model> model;
    std::shared_ptr<Shader> shader;
    std::shared_ptr<Material> material;
} ;

struct Transform
{
    glm::vec3 position{0.0, 0.0, 0.0};
    glm::vec3 rotation{0.0, 0.0, 0.0};
    glm::vec3 scale{1.0, 1.0, 1.0};
} ;

class Entity
{
    private:
        std::string _name;
        std::uint32_t _id;
        Transform _transform;
        std::unique_ptr<Renderable> _renderable;
    
    public:
        Entity(): _name(), _id(generateEntityID()) {};
        Entity(std::string name): _name(name), _id(generateEntityID()) {};
        ~Entity() {};
        
        void setRenderable(Renderable renderable) { _renderable = std::make_unique<Renderable>(std::move(renderable)); };
        std::string getName() const { return _name; };
        std::uint32_t getID() const { return _id; };
        Transform getTransform() const { return _transform; }; 
        glm::mat4 getModelMatrix() const;
        Renderable* getRenderable() { return _renderable.get(); };
        const Renderable* getRenderable() const { return _renderable.get(); };
        void setName(std::string name) { _name = name; };
        void setTransformPos(const glm::vec3& pos) { _transform.position = pos; };
        void setTransformRotation(const glm::vec3& rotation) { _transform.rotation = rotation; };
        void setTransformScale(const glm::vec3& scale) { _transform.scale = scale; };
        void update(float deltaTime);
} ;

std::ostream& operator<<(std::ostream& out, const Entity& entity);

#endif