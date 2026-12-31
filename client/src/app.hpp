#pragma once

#include "SDL3/SDL_init.h"
#include "engine/core/time.hpp"
#include "engine/graphics/renderer.hpp"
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
  inline static Time applicationTime;

public:
  App() : context({nullptr, Renderer({})}) {};

  void init(const char *windowTitle);
  void iterate();
  SDL_AppResult handleEvent(SDL_Event &event);
  void close();
};
