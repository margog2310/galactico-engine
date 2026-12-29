#include "galactico.hpp"

std::uint32_t generateEntityID()
{
    static std::uint32_t id {0};
    return ++id;
}

std::ostream& operator<<(std::ostream& out, const Entity& entity)
{
    return out << entity.getName() << "(" << entity.getID() << ")";
}

glm::mat4 Entity::getModelMatrix() const
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, _transform.position);
    model = glm::rotate(model, glm::radians(_transform.rotation.x), glm::vec3{1.0f, 0.0f, 0.0f});
    model = glm::rotate(model, glm::radians(_transform.rotation.y), glm::vec3{0.0f, 1.0f, 0.0f});
    model = glm::rotate(model, glm::radians(_transform.rotation.z), glm::vec3{0.0f, 0.0f, 1.0f});
    model = glm::scale(model, _transform.scale);
    return model;
}

void Entity::update(float deltaTime)
{
    (void)deltaTime;
}