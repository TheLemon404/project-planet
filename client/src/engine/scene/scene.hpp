#pragma once

#include <iostream>
#include <memory>
#include <unordered_map>
#include <uuid.h>

#include "../core/logging.hpp"
#include "entity.hpp"

class Scene {
private:
  std::unordered_map<uuids::uuid, std::shared_ptr<Entity>> entities;

public:
  void add(std::shared_ptr<Entity> entity) {
    ENGINE_ASSERT(entity);
    entities[entity->getUUID()] = entity;
  }

  void remove(std::shared_ptr<Entity> entity) {
    ENGINE_ASSERT(entity);
    entities.erase(entity->getUUID());
  }

  void remove(const uuids::uuid uuid) {
    ENGINE_ASSERT(entities.find(uuid) != entities.end());
    entities.erase(uuid);
  }

  std::shared_ptr<Entity> getEntity(uuids::uuid uuid) {
    ENGINE_ASSERT(entities.find(uuid) != entities.end());
    return entities[uuid];
  }
};
