#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "geometry.hpp"
#include "shader.hpp"

namespace Engine {

struct PipelineSettings {
	bool depthTest = true;
	bool depthWrite = true;
	SDL_GPUCompareOp depthCompareOp = SDL_GPU_COMPAREOP_LESS;
	SDL_GPUTextureFormat depthFormat = SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT;
	SDL_GPUCullMode cullMode = SDL_GPU_CULLMODE_BACK;
	SDL_GPUFillMode fillMode = SDL_GPU_FILLMODE_FILL;
};

class RenderPipeline {
	SDL_GPUGraphicsPipeline* handle;
	RendererContext& rendererContext;

	public:
		RenderPipeline(RendererContext& rendererContext, BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader, PipelineSettings settings = {});

		void dispose();

		SDL_GPUGraphicsPipeline* getHandle() { return handle; }
};

}
