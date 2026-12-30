#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
namespace Engine {

class GPUTexture {
    RendererContext& context;

public:
    SDL_GPUTexture* handle = nullptr;
    SDL_GPUTextureFormat format = SDL_GPUTextureFormat::SDL_GPU_TEXTUREFORMAT_A8_UNORM;
    uint32_t width = 0, height = 0;

    GPUTexture(const GPUTexture& other) = delete;
    GPUTexture& operator=(const GPUTexture& other) = delete;
    GPUTexture(GPUTexture&& other) : context(other.context), handle(other.handle), width(other.width), height(other.height) {
        other.handle = nullptr;
    }
    GPUTexture& operator=(GPUTexture&& other) {
        context = other.context;
        handle = other.handle;
        width = other.width;
        height = other.height;
        other.handle = nullptr;
        return *this;
    }

    GPUTexture(RendererContext& context) : context(context) {}
    GPUTexture(RendererContext& context, SDL_GPUTexture* handle, uint32_t width, uint32_t height) : context(context), handle(handle), width(width), height(height) {}
    ~GPUTexture() = default;

    void dispose();
};

}
