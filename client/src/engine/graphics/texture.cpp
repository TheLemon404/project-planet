#include "texture.hpp"
#include "SDL3/SDL_gpu.h"

using namespace Engine;

void GPUTexture::dispose() {
    if (handle) {
        SDL_ReleaseGPUTexture(context.device, handle);
        handle = nullptr;
    }
}
