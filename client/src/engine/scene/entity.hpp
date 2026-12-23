#pragma once

#include <uuid.h>

class Entity {
  uuids::uuid uuid;

public:
  const uuids::uuid getUUID() const { return uuid; }
};
