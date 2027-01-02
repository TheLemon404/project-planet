#pragma once

#include <entt/entt.hpp>
#include <memory>
#include "../core/transform.hpp"

#include "entity.hpp"
#include "entt/entity/fwd.hpp"
#include "system.hpp"

namespace Engine {

class Scene {
private:
    std::unordered_map<std::string, Entity> namedEntities;
    std::unordered_map<size_t, std::shared_ptr<System>> systems;
    entt::registry registry;

public:
    void init();
    void preDraw(Time& time);
    void postDraw(Time& time);
    void end();

    Entity createEntity(std::string name = "") {
        entt::entity e = registry.create();
        Entity entity = { e, this };
        if (!name.empty()) namedEntities[name] = entity;
        return entity;
    }

    void remove(Entity& entity) {
        registry.destroy(entity.getHandle());
        for (auto it = namedEntities.begin(); it != namedEntities.end(); ++it) {
            if (it->second.getHandle() == entity.getHandle()) {
                namedEntities.erase(it);
                break;
            }
        }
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

    template<typename T, typename... Args>
    T& addSystem(Args&&... args) {
        systems.emplace(typeid(T).hash_code(), std::make_shared<T>(std::forward<Args>(args)...));
        return *std::static_pointer_cast<T>(systems.at(typeid(T).hash_code()));
    }

    template<typename T>
    void removeSystem() {
        systems.erase(typeid(T).hash_code());
    }

    template<typename T>
    T& getSystem() {
        ENGINE_ASSERT(hasSystem<T>());
        return *std::static_pointer_cast<T>(systems.at(typeid(T).hash_code()));
    }

    template<typename T>
    bool hasSystem() {
        return systems.contains(typeid(T).hash_code());
    }

    entt::registry& getRegistry() {
        return registry;
    }
};

}
