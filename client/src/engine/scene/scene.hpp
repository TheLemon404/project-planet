#pragma once

#include <entt/entt.hpp>
#include "../core/transform.hpp"

#include "entity.hpp"
#include "entt/entity/fwd.hpp"

namespace Engine {

class Scene {
private:
    std::unordered_map<std::string, Entity> namedEntities;
    entt::registry registry;

public:
    Entity createEntity(std::string name = "") {
        entt::entity e = registry.create();
        Entity entity = { e, this, name };
        if (!name.empty()) namedEntities[name] = entity;
        return entity;
    }

    void remove(Entity& entity) {
        registry.destroy(entity.getHandle());
        if (!entity.getName().empty()) namedEntities.erase(entity.getName());
    }

    Entity getEntityByName(std::string name) {
        return namedEntities[name];
    }

    bool hasEntityByName(std::string name) {
        return namedEntities.find(name) != namedEntities.end();
    }

    template<typename T>
    bool hashAnyComponent() {
        return registry.view<T>().size() > 0;
    }

    template<typename T>
    T& getAnyComponent() {
        return registry.get<T>(registry.view<T>().front());
    }

    template <typename T, typename... Args>
    T& addComponent(Entity entity, Args&&... args) {
        return registry.emplace<T>(entity.getHandle(), T{ std::forward<Args>(args)... });
    }

    template<typename T>
    bool hasComponent(Entity entity) {
        return registry.any_of<T>(entity.getHandle());
    }

    template<typename T>
    T& getComponent(Entity entity) {
        return registry.get<T>(entity.getHandle());
    }

    template<typename T>
    void removeComponent(Entity entity) {
        registry.remove<T>(entity.getHandle());
    }

    entt::registry& getRegistry() {
        return registry;
    }
};

}
