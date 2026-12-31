#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
namespace Engine {

class GPUTexture {
    RendererContext& context;
    SDL_GPUTransferBuffer* transferBuffer = nullptr;
    void createTransferBuffer();

public:
    SDL_GPUTexture* handle = nullptr;
    SDL_GPUTextureFormat format = SDL_GPUTextureFormat::SDL_GPU_TEXTUREFORMAT_A8_UNORM;
    uint32_t width = 0, height = 0, channels = 4;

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

    static uint32_t getChannels(SDL_GPUTextureFormat format);

    GPUTexture(RendererContext& context);
    GPUTexture(RendererContext& context, SDL_GPUTexture* handle, uint32_t width, uint32_t height, uint32_t channels);
    ~GPUTexture() = default;

    void upload(void* data, uint32_t width, uint32_t height, uint32_t channels);

    void dispose();
};

}
