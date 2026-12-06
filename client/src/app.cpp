#include "app.hpp"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include <stdio.h>

void App::init(const char *windowTitle) {
  context.window =
      SDL_CreateWindow(windowTitle, 800, 600, SDL_WINDOW_RESIZABLE);
}

void App::iterate() {}

SDL_AppResult App::handleEvent(SDL_Event &event) {
  if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

void App::close() { SDL_DestroyWindow(context.window); }
