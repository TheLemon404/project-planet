#include "buffer.hpp"
#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_stdinc.h"
#include "renderer.hpp"

GPUBuffer GPUBuffer::create(size_t size, Renderer& renderer) {
	SDL_GPUBufferCreateInfo bufferInfo{};
	bufferInfo.size = size;
	bufferInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
	SDL_GPUBuffer* buffer = SDL_CreateGPUBuffer(renderer.getContext().device, &bufferInfo);
	
	if (!buffer) {
		//throw error here
	}

	return GPUBuffer(size, buffer, renderer);
}

GPUBuffer::GPUBuffer(size_t size, SDL_GPUBuffer* handle, Renderer& renderer) : size(size), handle(handle), renderer(renderer) {
	SDL_GPUTransferBufferCreateInfo transferBufferInfo{};
	transferBufferInfo.size = size;
	transferBufferInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
	
	transferBuffer = SDL_CreateGPUTransferBuffer(renderer.getContext().device, &transferBufferInfo);
	if (!transferBuffer) {
		//throw error here
	}
}

GPUBuffer::~GPUBuffer() {
	release();
}

void GPUBuffer::upload(void* data, size_t size) {
	void* gpuAllocatedData = SDL_MapGPUTransferBuffer(renderer.getContext().device, transferBuffer, false);
	if (!gpuAllocatedData) {
		//throw error here
	}
	SDL_memcpy(gpuAllocatedData, data, size);
	SDL_UnmapGPUTransferBuffer(renderer.getContext().device, transferBuffer);

	SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(renderer.getContext().device);
	if (!commandBuffer) {
		//throw error here
	}
	SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);
	if (!copyPass) {
		//throw error here
	}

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
	SDL_ReleaseGPUBuffer(renderer.getContext().device, handle);
	SDL_ReleaseGPUTransferBuffer(renderer.getContext().device, transferBuffer);
}
