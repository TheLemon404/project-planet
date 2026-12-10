#pragma once

#include "SDL3/SDL_gpu.h"
#include "renderer.hpp"
enum class ShaderType {
	VERTEX,
	FRAGMENT,
};

class Shader {
	private:
		Renderer& renderer;
		SDL_GPUShader* handle;
				
	public:
		Shader(Renderer& renderer, const ShaderType type, const char* shaderPath);
		~Shader() { release(); }

		const ShaderType type;
		void release();

		SDL_GPUShader* getHandle() { return handle; }
};
