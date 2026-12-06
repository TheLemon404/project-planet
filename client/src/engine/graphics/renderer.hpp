#pragma once

#include <SDL3/SDL.h>

struct RendererSettings {
  bool anti_aliasing = false;
};

class Renderer {
  const RendererSettings settings;

public:
  Renderer(const RendererSettings settings);

  void init();
};
