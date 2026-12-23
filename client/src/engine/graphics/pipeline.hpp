#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "geometry.hpp"
#include "shader.hpp"

namespace Engine {

class RenderPipeline {
	SDL_GPUGraphicsPipeline* handle;
	RendererContext& rendererContext;

	public:
		RenderPipeline(RendererContext& rendererContext, BufferGeometry& geometry, Shader& vertexShader, Shader& fragmentShader);
		~RenderPipeline() { dispose(); }

		void dispose();

		SDL_GPUGraphicsPipeline* getHandle() { return handle; }
};

}
