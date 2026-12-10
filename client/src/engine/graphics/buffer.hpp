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
	GPUBuffer(size_t size, RendererContext& rendererContext);
	~GPUBuffer();

	void upload(void* data, size_t size);
	void release();

	SDL_GPUBuffer* getHandle() { return handle; }
};

}
