#include "shader.hpp"
#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_iostream.h"
#include "SDL3/SDL_stdinc.h"
#include "../core/logging.hpp"

#include <spirv_reflect.h>
#include <cstdint>

using namespace Engine;

Shader::Shader(RendererContext& rendererContext, const ShaderType type, const char *shaderPath) : rendererContext(rendererContext), type(type) {
	size_t shaderCodeSize;
	void* shaderCode = SDL_LoadFile(shaderPath, &shaderCodeSize);

	SpvReflectShaderModule reflectionModule;
	SpvReflectResult reflectionResult = spvReflectCreateShaderModule(shaderCodeSize, shaderCode, &reflectionModule);
	ENGINE_ASSERT(reflectionResult == SPV_REFLECT_RESULT_SUCCESS);

	SDL_GPUShaderCreateInfo shaderInfo{};
	shaderInfo.code = (uint8_t*)shaderCode;
	shaderInfo.code_size = shaderCodeSize;
	shaderInfo.entrypoint = type == ShaderType::VERTEX ? "vertexMain" : "fragmentMain";
	shaderInfo.stage = type == ShaderType::VERTEX ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
	shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;

	//in the future, these will be populated via shader reflection
	shaderInfo.num_samplers = 0;
	shaderInfo.num_storage_buffers = 0;
	shaderInfo.num_storage_textures = 0;
	shaderInfo.num_uniform_buffers = 0;

	handle = SDL_CreateGPUShader(rendererContext.device, &shaderInfo);
	SDL_free(shaderCode);
	
	if(!handle) {
		//throw error here
	}
}

void Shader::release() {
	if(handle) {
		SDL_ReleaseGPUShader(rendererContext.device, handle);
		handle = nullptr;
	}
}
