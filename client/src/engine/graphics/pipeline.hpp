#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "shader.hpp"

namespace Engine {

class RenderPipeline {
	SDL_GPUGraphicsPipeline* handle;
	RendererContext& rendererContext;	

	public:
		RenderPipeline(RendererContext& rendererContext, Shader& vertexShader, Shader& fragmentShader);
		~RenderPipeline() { release(); }

		void release();

		SDL_GPUGraphicsPipeline* getHandle() { return handle; }
};

}
