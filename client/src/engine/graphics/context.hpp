#pragma once

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_video.h>

namespace Engine {

struct RendererContext {
  SDL_Window *window;
  SDL_GPUDevice* device;
};

}
