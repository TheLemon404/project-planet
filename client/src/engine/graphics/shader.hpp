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
		
		Shader(Renderer& renderer, SDL_GPUShader* handle, const ShaderType type) : renderer(renderer), handle(handle), type(type) {};
		~Shader();
		
	public:
		const ShaderType type;
		void release();
		
		static Shader create(Renderer& renderer, const ShaderType type, const char* shaderPath);

		SDL_GPUShader* getHandle() { return handle; }
};
