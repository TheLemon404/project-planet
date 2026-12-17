#pragma once

#include <cstdint>

class Entity {
  uint32_t uuid;

public:
  const uint32_t getUUID() { return uuid; }
};
