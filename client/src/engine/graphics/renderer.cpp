#include "renderer.hpp"
#include "SDL3/SDL_gpu.h"

void Renderer::init(SDL_Window *window) {

  context.device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
  if (!context.device) {
    // todo throw error
  }

  if (!SDL_ClaimWindowForGPUDevice(context.device, context.window)) {
    // todo throw error
  }
}

void Renderer::dispose() { SDL_DestroyGPUDevice(context.device); }
