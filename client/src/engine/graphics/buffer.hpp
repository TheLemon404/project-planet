#pragma once

#include <cstddef>
#include <SDL3/SDL_gpu.h>

#include "context.hpp"

namespace Engine {

class GPUBuffer {
	size_t size;
	SDL_GPUBuffer* handle;
	SDL_GPUTransferBuffer* transferBuffer;
	RendererContext& rendererContext;

public:
	GPUBuffer(size_t size, RendererContext& rendererContext, SDL_GPUBufferUsageFlags usage = SDL_GPU_BUFFERUSAGE_VERTEX);
	GPUBuffer(const GPUBuffer&) = delete;
	GPUBuffer& operator=(const GPUBuffer&) = delete;
	GPUBuffer(GPUBuffer&& other) noexcept : size(other.size), handle(other.handle), transferBuffer(other.transferBuffer), rendererContext(other.rendererContext) {
		other.handle = nullptr;
		other.transferBuffer = nullptr;
	}
	~GPUBuffer();

	void upload(void* data, size_t size);
	void release();

	SDL_GPUBuffer* getHandle() { return handle; }
	size_t getSize() { return size; }
};

}
