#include "shader.hpp"
#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_iostream.h"
#include "SDL3/SDL_stdinc.h"
#include "../core/logging.hpp"

#include <memory>
#include <spirv_reflect.h>
#include <cstdint>

using namespace Engine;

Shader::Shader(RendererContext& rendererContext, const char *shaderPath) : rendererContext(rendererContext), shaderPath(shaderPath) {
	size_t shaderCodeSize;
	void* shaderCode = SDL_LoadFile(shaderPath, &shaderCodeSize);

	SpvReflectShaderModule reflectionModule;
	SpvReflectResult reflectionResult = spvReflectCreateShaderModule(shaderCodeSize, shaderCode, &reflectionModule);
	ENGINE_ASSERT(reflectionResult == SPV_REFLECT_RESULT_SUCCESS);

	SDL_GPUShaderStage sdlShaderStage;
	switch(reflectionModule.shader_stage) {
		case SPV_REFLECT_SHADER_STAGE_VERTEX_BIT:
			reflectionInfo.type = ShaderType::VERTEX;
			sdlShaderStage = SDL_GPU_SHADERSTAGE_VERTEX;
			break;
		case SPV_REFLECT_SHADER_STAGE_FRAGMENT_BIT:
			reflectionInfo.type = ShaderType::FRAGMENT;
			sdlShaderStage = SDL_GPU_SHADERSTAGE_FRAGMENT;
			break;
		default:
			ENGINE_FATAL("Shader type not recognized for: {}", shaderPath);
	}

	SDL_GPUShaderCreateInfo shaderInfo{};
	shaderInfo.code = (uint8_t*)shaderCode;
	shaderInfo.code_size = shaderCodeSize;
	shaderInfo.entrypoint = reflectionModule.entry_point_name;
	shaderInfo.stage = sdlShaderStage;
	shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;

	//in the future, these will be populated via shader reflection
	shaderInfo.num_samplers = 0;
	shaderInfo.num_storage_buffers = 0;
	shaderInfo.num_storage_textures = 0;
	shaderInfo.num_uniform_buffers = 0;

	handle = SDL_CreateGPUShader(rendererContext.device, &shaderInfo);
	SDL_free(shaderCode);

	ENGINE_ASSERT(handle);
}

std::shared_ptr<Shader> Shader::getOrCreate(RendererContext& rendererContext, const char* shaderPath) {
	if (!shaderCache.contains(shaderPath)) {
		shaderCache.emplace(shaderPath, std::shared_ptr<Shader>(new Shader(rendererContext, shaderPath)));
	}
	return shaderCache.at(shaderPath);
}

void Shader::clearShaderCache() {
    for (auto& entry : shaderCache) {
        entry.second->dispose();
    }
    shaderCache.clear();
}

void Shader::dispose() {
	if(handle) {
		SDL_ReleaseGPUShader(rendererContext.device, handle);
		handle = nullptr;
	}
}
