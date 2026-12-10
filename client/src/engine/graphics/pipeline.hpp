#pragma once

#include "SDL3/SDL_gpu.h"
#include "renderer.hpp"
#include "shader.hpp"

class RenderPipeline {
	SDL_GPUGraphicsPipeline* handle;
	Renderer& renderer;	

	RenderPipeline(Renderer& renderer, SDL_GPUGraphicsPipeline* handle) : 
		renderer(renderer), handle(handle) {}
	~RenderPipeline() { release(); }

	public:
		static RenderPipeline create(Renderer& renderer, Shader& vertexShader, Shader& fragmentShader);
		void release();
};
