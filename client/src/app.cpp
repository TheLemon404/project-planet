#include "app.hpp"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "common.h"
#include "engine/core/logging.hpp"
#include "engine/graphics/renderer.hpp"
#include <spdlog.h>
#include <stdio.h>


void App::init(const char *windowTitle) {
  INIT_LOGGING();
  ENGINE_LOG_INFO("Starting Application {}", windowTitle);

  context.window =
      SDL_CreateWindow(windowTitle, 800, 600, SDL_WINDOW_RESIZABLE);
  context.renderer.init(context.window);
}

void App::iterate() { context.renderer.render(nullptr); }

SDL_AppResult App::handleEvent(SDL_Event &event) {
  if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

void App::close() {
  context.renderer.dispose();
  SDL_DestroyWindow(context.window);
}
