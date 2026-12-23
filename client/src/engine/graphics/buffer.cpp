#include "buffer.hpp"
#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_stdinc.h"
#include "../core/logging.hpp"

using namespace Engine;

GPUBuffer::GPUBuffer(size_t size, RendererContext& rendererContext, SDL_GPUBufferUsageFlags usage) : size(size), rendererContext(rendererContext) {
	SDL_GPUBufferCreateInfo bufferInfo{};
	bufferInfo.size = size;
	bufferInfo.usage = usage;
	handle = SDL_CreateGPUBuffer(rendererContext.device, &bufferInfo);

	ENGINE_ASSERT(handle);

	SDL_GPUTransferBufferCreateInfo transferBufferInfo{};
	transferBufferInfo.size = size;
	transferBufferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;

	transferBuffer = SDL_CreateGPUTransferBuffer(rendererContext.device, &transferBufferInfo);

	ENGINE_ASSERT(transferBuffer);
}

GPUBuffer::~GPUBuffer() {
	release();
}

void GPUBuffer::upload(void* data, size_t size) {
	void* gpuAllocatedData = SDL_MapGPUTransferBuffer(rendererContext.device, transferBuffer, false);
	ENGINE_ASSERT(gpuAllocatedData);

	SDL_memcpy(gpuAllocatedData, data, size);
	SDL_UnmapGPUTransferBuffer(rendererContext.device, transferBuffer);

	SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(rendererContext.device);
	ENGINE_ASSERT(commandBuffer);

	SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);
	ENGINE_ASSERT(copyPass);

	SDL_GPUTransferBufferLocation location{};
	location.transfer_buffer = transferBuffer;
	location.offset = 0;
	SDL_GPUBufferRegion region{};
	region.buffer = handle;
	region.offset = 0;
	region.size = size;

	SDL_UploadToGPUBuffer(copyPass, &location, &region, true);

	SDL_EndGPUCopyPass(copyPass);
	SDL_SubmitGPUCommandBuffer(commandBuffer);
}

void GPUBuffer::release() {
	if (handle) {
		SDL_ReleaseGPUBuffer(rendererContext.device, handle);
		handle = nullptr;
	}
	if (transferBuffer) {
		SDL_ReleaseGPUTransferBuffer(rendererContext.device, transferBuffer);
		transferBuffer = nullptr;
	}
}
