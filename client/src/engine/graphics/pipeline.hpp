#pragma once

#include "SDL3/SDL_gpu.h"
#include "renderer.hpp"
#include "shader.hpp"

class RenderPipeline {
	SDL_GPUGraphicsPipeline* handle;
	Renderer& renderer;	

	public:
		RenderPipeline(Renderer& renderer, Shader& vertexShader, Shader& fragmentShader);
		~RenderPipeline() { release(); }

		void release();

		SDL_GPUGraphicsPipeline* getHandle() { return handle; }
};
