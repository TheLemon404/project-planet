#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"

namespace Engine {

struct ShaderReflectionInfo {
	
};

enum class ShaderType {
	VERTEX,
	FRAGMENT,
};

class Shader {
	private:
		ShaderReflectionInfo reflectionInfo;
		RendererContext& rendererContext;
		SDL_GPUShader* handle;
				
	public:
		Shader(RendererContext& rendererContext, const ShaderType type, const char* shaderPath);
		~Shader() { release(); }

		const ShaderType type;
		void release();

		SDL_GPUShader* getHandle() { return handle; }
		const ShaderReflectionInfo& getReflectionInfo() { return reflectionInfo; }
};

}
