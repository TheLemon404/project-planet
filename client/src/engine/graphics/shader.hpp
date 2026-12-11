#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"

namespace Engine {
	
enum class ShaderType {
	VERTEX,
	FRAGMENT,
};

struct ShaderReflectionInfo {
	uint32_t numSamplers;
	uint32_t numStorageBuffers;
	uint32_t numStorageTextures;
	uint32_t numUniformBuffers;
	ShaderType type;
};

class Shader {
	private:
		ShaderReflectionInfo reflectionInfo;
		RendererContext& rendererContext;
		SDL_GPUShader* handle;
				
	public:
		Shader(RendererContext& rendererContext, const char* shaderPath);
		~Shader() { release(); }

		void release();

		SDL_GPUShader* getHandle() { return handle; }
		const ShaderReflectionInfo& getReflectionInfo() { return reflectionInfo; }
};

}
