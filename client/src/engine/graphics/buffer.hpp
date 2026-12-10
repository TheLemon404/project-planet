#pragma once

#include <cstddef>

#include "SDL3/SDL_gpu.h"
#include "renderer.hpp"

class GPUBuffer {
	size_t size;
	SDL_GPUBuffer* handle;
	SDL_GPUTransferBuffer* transferBuffer;
	Renderer& renderer;

	GPUBuffer(size_t size, SDL_GPUBuffer* handle, Renderer& renderer);
	~GPUBuffer();
	
public:
	void upload(void* data, size_t size);
	void release();

	static GPUBuffer create(size_t size, Renderer& renderer);
};
