#pragma once

#include <cstddef>

#include "SDL3/SDL_gpu.h"
#include "renderer.hpp"

class GPUBuffer {
	size_t size;
	SDL_GPUBuffer* handle;
	SDL_GPUTransferBuffer* transferBuffer;
	Renderer& renderer;
	
public:
	GPUBuffer(size_t size, Renderer& renderer);
	~GPUBuffer();

	void upload(void* data, size_t size);
	void release();

	SDL_GPUBuffer* getHandle() { return handle; }
};
