#include "texture.hpp"
#include "../core/logging.hpp"
#include "SDL3/SDL_gpu.h"

using namespace Engine;

uint32_t GPUTexture::getChannels(SDL_GPUTextureFormat format) {
    switch(format) {
        // 1-channel formats
        case SDL_GPU_TEXTUREFORMAT_A8_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R8_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R8_SNORM:
        case SDL_GPU_TEXTUREFORMAT_R8_UINT:
        case SDL_GPU_TEXTUREFORMAT_R8_INT:
        case SDL_GPU_TEXTUREFORMAT_R16_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R16_SNORM:
        case SDL_GPU_TEXTUREFORMAT_R16_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R16_UINT:
        case SDL_GPU_TEXTUREFORMAT_R16_INT:
        case SDL_GPU_TEXTUREFORMAT_R32_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R32_UINT:
        case SDL_GPU_TEXTUREFORMAT_R32_INT:
        case SDL_GPU_TEXTUREFORMAT_D16_UNORM:
        case SDL_GPU_TEXTUREFORMAT_D24_UNORM:
        case SDL_GPU_TEXTUREFORMAT_D32_FLOAT:
            return 1;

        // 2-channel formats
        case SDL_GPU_TEXTUREFORMAT_R8G8_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R8G8_SNORM:
        case SDL_GPU_TEXTUREFORMAT_R8G8_UINT:
        case SDL_GPU_TEXTUREFORMAT_R8G8_INT:
        case SDL_GPU_TEXTUREFORMAT_R16G16_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R16G16_SNORM:
        case SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R16G16_UINT:
        case SDL_GPU_TEXTUREFORMAT_R16G16_INT:
        case SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R32G32_UINT:
        case SDL_GPU_TEXTUREFORMAT_R32G32_INT:
        case SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT:
        case SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT:
            return 2;

        // 3-channel formats (packed)
        case SDL_GPU_TEXTUREFORMAT_B5G6R5_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT:
            return 3;

        // 4-channel formats (includes all standard swapchain formats)
        case SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB:
        case SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM:
        case SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM_SRGB:
        case SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM:
        case SDL_GPU_TEXTUREFORMAT_B5G5R5A1_UNORM:
        case SDL_GPU_TEXTUREFORMAT_B4G4R4A4_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM:
        case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_SNORM:
        case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UINT:
        case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_INT:
        case SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT:
        case SDL_GPU_TEXTUREFORMAT_R32G32B32A32_UINT:
        case SDL_GPU_TEXTUREFORMAT_R32G32B32A32_INT:
            return 4;

        default:
            return 0; // Compressed or invalid formats
    }
}

void GPUTexture::createTransferBuffer() {
    if (transferBuffer) {
        SDL_ReleaseGPUTransferBuffer(context.device, transferBuffer);
        transferBuffer = nullptr;
    }

    SDL_GPUTransferBufferCreateInfo transferBufferInfo{};
    transferBufferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    transferBufferInfo.size = width * height * channels;

    transferBuffer = SDL_CreateGPUTransferBuffer(context.device, &transferBufferInfo);

    ENGINE_ASSERT(transferBuffer);
}

GPUTexture::GPUTexture(RendererContext& context) : context(context) {
}

GPUTexture::GPUTexture(RendererContext& context, SDL_GPUTexture* handle, uint32_t width, uint32_t height, uint32_t channels)
: context(context), handle(handle), width(width), height(height), channels(channels) {
}

void GPUTexture::upload(void* data, uint32_t width, uint32_t height, uint32_t channels) {
    this->width = width;
    this->height = height;
    this->channels = channels;

    if(!transferBuffer) {
        createTransferBuffer();
    }

    void* gpuAllocatedData = SDL_MapGPUTransferBuffer(context.device, transferBuffer, false);
    ENGINE_ASSERT(gpuAllocatedData);

    SDL_memcpy(transferBuffer, data, width * height * channels);
    SDL_UnmapGPUTransferBuffer(context.device, transferBuffer);

    SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(context.device);
    ENGINE_ASSERT(commandBuffer);

    SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);
    ENGINE_ASSERT(copyPass);

   	SDL_GPUTextureTransferInfo location{};
	location.transfer_buffer = transferBuffer;
	location.offset = 0;
	SDL_GPUTextureRegion region{};
	region.texture = handle;
	region.mip_level = 0;
	region.layer = 0;
	region.x = 0;
	region.y = 0;
	region.z = 0;
	region.w = width;
	region.h = height;
	region.d = 1;

    SDL_UploadToGPUTexture(copyPass, &location, &region, false);
    SDL_EndGPUCopyPass(copyPass);
}

void GPUTexture::dispose() {
    if (handle) {
        SDL_ReleaseGPUTexture(context.device, handle);
        handle = nullptr;
    }
    if (transferBuffer) {
		SDL_ReleaseGPUTransferBuffer(context.device, transferBuffer);
		transferBuffer = nullptr;
	}
}
