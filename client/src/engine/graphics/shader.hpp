#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "spirv_reflect.h"

#include <vector>
#include <unordered_map>
#include <string>

namespace Engine {

enum class ShaderType {
	VERTEX,
	FRAGMENT,
};

struct UniformMember {
	uint32_t binding = 0;
	uint32_t absoluteOffset = 0;
	uint32_t size = 0;
};

struct ShaderReflectionInfo {
	uint32_t numSamplers = 0;
	uint32_t numStorageBuffers = 0;
	uint32_t numStorageTextures = 0;
	uint32_t numUniformBuffers = 0;
	ShaderType type = ShaderType::VERTEX;
};

class Shader {
        std::string shaderPath;
		ShaderReflectionInfo reflectionInfo;
		RendererContext& rendererContext;
		SDL_GPUShader* handle;

		inline static std::unordered_map<std::string, std::shared_ptr<Shader>> shaderCache;

		std::unordered_map<std::string, UniformMember> uniformMembers;
		std::unordered_map<uint32_t, uint32_t> uniformBlockSize;

		Shader(RendererContext& rendererContext, const char* shaderPath);

		void populateUniformMembers(const SpvReflectBlockVariable* variableReflection, const std::string& name, uint32_t binding);

	public:
		static std::shared_ptr<Shader> getOrCreate(RendererContext& rendererContext, const char* shaderPath);
		static void disposeAndRemove(const char* shaderPath);
		static void clearShaderCache();

		void dispose();

		SDL_GPUShader* getHandle() { return handle; }
		const ShaderReflectionInfo& getReflectionInfo() { return reflectionInfo; }
		const std::string& getShaderPath() { return shaderPath; }

		RendererContext& getRendererContext() { return rendererContext; }

		const std::unordered_map<std::string, UniformMember>& getUniformMembers() { return uniformMembers; }
		const std::unordered_map<uint32_t, uint32_t>& getUniformBlockSize() { return uniformBlockSize; }
};

}
