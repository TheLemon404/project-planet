#pragma once

#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "ext/matrix_float4x4.hpp"
#include <unordered_map>
#include <string>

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
        std::string shaderPath;
		ShaderReflectionInfo reflectionInfo;
		RendererContext& rendererContext;
		SDL_GPUShader* handle;

		inline static std::unordered_map<std::string, std::shared_ptr<Shader>> shaderCache;

		Shader(RendererContext& rendererContext, const char* shaderPath);
	public:
		static std::shared_ptr<Shader> getOrCreate(RendererContext& rendererContext, const char* shaderPath);
		static void disposeAndRemove(const char* shaderPath);
		static void clearShaderCache();

		void dispose();

		SDL_GPUShader* getHandle() { return handle; }
		const ShaderReflectionInfo& getReflectionInfo() { return reflectionInfo; }
		const std::string& getShaderPath() { return shaderPath; }
};

}
