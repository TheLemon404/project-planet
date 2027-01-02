#include "shader.hpp"
#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_iostream.h"
#include "SDL3/SDL_stdinc.h"
#include "../core/logging.hpp"

#include <memory>
#include <spirv_reflect.h>
#include <cstdint>

using namespace Engine;

void Shader::populateUniformMembers(const SpvReflectBlockVariable* variableReflection, const std::string& name, uint32_t binding) {
	std::string memberName = name.empty() ? variableReflection->name : (name + "." + variableReflection->name);

	if (variableReflection->member_count == 0) {
	    uniformMembers.emplace(memberName, UniformMember{ binding, variableReflection->absolute_offset, variableReflection->size });
	} else {
		uniformMembers.emplace(memberName, UniformMember{ binding, variableReflection->absolute_offset, variableReflection->size });
		for (uint32_t i = 0; i < variableReflection->member_count; ++i) {
			populateUniformMembers(&variableReflection->members[i], memberName, binding);
		}
	}
}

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

	uint32_t numBindings = 0;
	reflectionResult = spvReflectEnumerateDescriptorBindings(&reflectionModule, &numBindings, nullptr);
	ENGINE_ASSERT(reflectionResult == SPV_REFLECT_RESULT_SUCCESS);
	std::vector<SpvReflectDescriptorBinding*> bindings(numBindings);
	reflectionResult = spvReflectEnumerateDescriptorBindings(&reflectionModule, &numBindings, bindings.data());
	ENGINE_ASSERT(reflectionResult == SPV_REFLECT_RESULT_SUCCESS);

	uint32_t expectedUboSet = (sdlShaderStage == SDL_GPU_SHADERSTAGE_VERTEX) ? 1 : 3;
	for (const SpvReflectDescriptorBinding* binding : bindings) {
		if (binding->descriptor_type == SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER
			|| binding->descriptor_type == SPV_REFLECT_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC) {
			if (binding->set != expectedUboSet) {
				ENGINE_FATAL("Uniform buffer binding set mismatch: {} != {}", binding->set, expectedUboSet);
			}
			reflectionInfo.numUniformBuffers++;
			uniformBlockSize.emplace(binding->binding, binding->block.size);
			std::string memberName = binding->name;
			uniformMembers.emplace(memberName, UniformMember{ binding->binding, 0, binding->block.size });
			for (size_t i = 0; i < binding->block.member_count; i++) {
				const SpvReflectBlockVariable* member = &binding->block.members[i];
				populateUniformMembers(member, binding->name, binding->binding);
			}
		}
	}

	SDL_GPUShaderCreateInfo shaderInfo{};
	shaderInfo.code = (uint8_t*)shaderCode;
	shaderInfo.code_size = shaderCodeSize;
	shaderInfo.entrypoint = reflectionModule.entry_point_name;
	shaderInfo.stage = sdlShaderStage;
	shaderInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;
	shaderInfo.num_uniform_buffers = reflectionInfo.numUniformBuffers;

	handle = SDL_CreateGPUShader(rendererContext.device, &shaderInfo);
	SDL_free(shaderCode);

	ENGINE_ASSERT(handle);

	ENGINE_LOG_INFO("Shader created: {}", shaderPath);
}

std::shared_ptr<Shader> Shader::getOrCreate(RendererContext& rendererContext, const char* shaderPath) {
	if (!shaderCache.contains(shaderPath)) {
		shaderCache.emplace(shaderPath, std::shared_ptr<Shader>(new Shader(rendererContext, shaderPath)));
	}
	return shaderCache.at(shaderPath);
}

void Shader::disposeAndRemove(const char* shaderPath) {
	if (shaderCache.contains(shaderPath)) {
		shaderCache.at(shaderPath)->dispose();
		shaderCache.erase(shaderPath);
	}
}

void Shader::clearShaderCache() {
    for (auto& entry : shaderCache) {
        entry.second->dispose();
    }
    shaderCache.clear();
}

void Shader::dispose() {
	if(handle) {
		ENGINE_LOG_INFO("Shader disposed: {}", shaderPath);
		SDL_ReleaseGPUShader(rendererContext.device, handle);
		handle = nullptr;
	}
}
