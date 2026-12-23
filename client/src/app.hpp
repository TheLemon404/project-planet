#pragma once

#include "SDL3/SDL_init.h"
#include "engine/graphics/renderer.hpp"
#include "engine/scene/entity.hpp"
#include <SDL3/SDL.h>

using namespace Engine;

struct AppContext {
  SDL_Window *window;
  Renderer renderer;
};

class App {
private:
  AppContext context;
  Scene scene;
  Entity mesh;
  std::shared_ptr<BufferGeometry> testGeo;
  std::shared_ptr<RenderPipeline> testPipeline;

public:
  App() : context({nullptr, Renderer({})}) {};

  void init(const char *windowTitle);
  void iterate();
  SDL_AppResult handleEvent(SDL_Event &event);
  void close();
};
