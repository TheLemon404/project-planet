#pragma once

#include <iostream>
#include <memory>
#include <unordered_map>


#include "../core/logging.hpp"
#include "entity.hpp"

class Scene {
private:
  std::unordered_map<uint32_t, std::shared_ptr<Entity>> entities;

public:
  void add(std::shared_ptr<Entity> entity) {
    ENGINE_ASSERT(entity);
    entities[entity->getUUID()] = entity;
  }

  void remove(std::shared_ptr<Entity> entity) {
    ENGINE_ASSERT(entity);
    entities.erase(entity->getUUID());
  }

  void remove(const uint32_t uuid) {
    ENGINE_ASSERT(entities.find(uuid) != entities.end());
    entities.erase(uuid);
  }

  std::shared_ptr<Entity> getEntity(uint32_t uuid) {
    ENGINE_ASSERT(entities.find(uuid) != entities.end());
    return entities[uuid];
  }
};
