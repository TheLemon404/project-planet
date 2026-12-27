#pragma once

#include <entt/entt.hpp>

#include "entity.hpp"
#include "entt/entity/fwd.hpp"

namespace Engine {

class Scene {
private:
    entt::registry registry;

public:
    Entity createEntity() {
        return { registry.create(), this };
    }

    void remove(Entity& entity) {
        registry.destroy(entity.getHandle());
    }

    template <typename T, typename... Args>
    void addComponent(Entity& entity, Args&&... args) {
        registry.emplace<T>(entity.getHandle(), T{ std::forward<Args>(args)... });
    }

    template<typename T>
    T& getComponent(Entity& entity) {
        return registry.get<T>(entity.getHandle());
    }

    template<typename T>
    void removeComponent(Entity& entity) {
        registry.remove<T>(entity.getHandle());
    }

    entt::registry& getRegistry() {
        return registry;
    }
};

}
