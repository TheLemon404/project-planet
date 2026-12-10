#pragma once

#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_video.h"
#include <SDL3/SDL.h>

struct RendererContext {
  SDL_Window *window;
  SDL_GPUDevice *device;
};

struct RendererSettings {
  bool anti_aliasing = false;
};

class Renderer {
  const RendererSettings settings;
  RendererContext context;

  void* testPipeline = nullptr;
  void* testBuffer = nullptr;

public:
  Renderer(const RendererSettings settings)
      : settings(settings), context({nullptr, nullptr}) {};

  void init(SDL_Window *window);
  void render();
  void dispose();

  const RendererContext& getContext() { return context; }
};
