#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_main.h>

#include "app.hpp"

App *app;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
  app = new App();
  app->init("test");
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
  app->iterate();
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  return app->handleEvent(*event);
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  app->close();
  delete app;
}
