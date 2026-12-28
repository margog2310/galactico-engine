#ifndef ENTITY_HPP
#define ENTITY_HPP

#include <cstdint>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

std::uint32_t generateEntityID();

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
    
    public:
    Entity(): _name(), _id(generateEntityID()) {};
    Entity(std::string name): _name(name), _id(generateEntityID()) {};
    ~Entity() {};
    
    std::string getName() const { return _name; };
    std::uint32_t getID() const { return _id; };
    Transform getTransform() const { return _transform; }; 
    glm::mat4 getModelMatrix() const;
    void setName(std::string name) { _name = name; };
    void setTransfromPos(glm::vec3 pos) {_transform.position = pos; };
} ;

std::ostream& operator<<(std::ostream& out, const Entity& entity);

#endif