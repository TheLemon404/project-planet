#pragma once

#include <entt/entt.hpp>

#include "entity.hpp"
#include "entt/entity/fwd.hpp"

class Scene {
private:
    entt::registry registry;

public:
    Entity createEntity() {
        return { registry.create() };
    }

    void remove(Entity& entity) {
        registry.destroy(entity.getHandle());
    }

    template <typename T, typename... Args>
    void addComponent(Entity& entity, Args&&... args) {
        registry.emplace<T>(entity.getHandle(), T{ std::forward<Args>(args)... });
    }

    entt::registry& getRegistry() {
        return registry;
    }
};
