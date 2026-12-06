#pragma once

#include "SDL3/SDL_init.h"
#include <SDL3/SDL.h>

struct AppContext {
  SDL_Window *window;
};

class App {
private:
  AppContext context;

public:
  void init(const char *windowTitle);
  void iterate();
  SDL_AppResult handleEvent(SDL_Event &event);
  void close();
};
