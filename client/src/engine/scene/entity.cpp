#include "entity.hpp"

#include "../core/logging.hpp"
#include "scene.hpp"

using namespace Engine;

const std::vector<Entity> Entity::getChildren() const {
    Transform& transform = ((Scene*)scene)->getComponent<Transform>(*this);
    std::vector<Entity> children(transform.getChildrenHandles().size());
    for (uint32_t handle : transform.getChildrenHandles()) {
        children.push_back(Entity(entt::entity(handle), scene));
    }
    return std::move(children);
}

const bool Entity::hasParent() const {
    Transform& transform = ((Scene*)scene)->getComponent<Transform>(*this);
    return transform.getParentHandle() != 0;
}

const Entity Entity::getParent() const {
    ENGINE_ASSERT(hasParent());

    Transform& transform = ((Scene*)scene)->getComponent<Transform>(*this);
    return Entity(entt::entity(transform.getParentHandle()), scene);
}
