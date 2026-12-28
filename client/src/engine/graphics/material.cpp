#include "material.hpp"
#include "SDL3/SDL_gpu.h"
#include "shader.hpp"
#include <cstdint>
#include <unordered_map>

using namespace Engine;

Material::Material(std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader)
	: vertexShader(vertexShader), fragmentShader(fragmentShader) {
    for (const auto& [binding, size] : vertexShader->getUniformBlockSize()) {
		vertexShaderBlockData.emplace(binding, std::vector<uint8_t>(size, 0));
    }
    for (const auto& [binding, size] : fragmentShader->getUniformBlockSize()) {
		fragmentShaderBlockData.emplace(binding, std::vector<uint8_t>(size, 0));
    }
}

void Material::setBuiltinTransformData(
	glm::mat4 transform,
	glm::mat4 view,
	glm::mat4 projection) {
	struct TransformData {
		glm::mat4 transform;
		glm::mat4 view;
		glm::mat4 projection;
	};
	TransformData transformData = {transform, view, projection};
	setUniformMemberData<TransformData>("transformData", transformData, ShaderType::VERTEX);
}

void Material::uploadUniformData(SDL_GPUCommandBuffer* commandBuffer) {
    for (const auto& [binding, blockData] : vertexShaderBlockData) {
        SDL_PushGPUVertexUniformData(commandBuffer, binding, blockData.data(), blockData.size());
    }
    for (const auto& [binding, blockData] : fragmentShaderBlockData) {
        SDL_PushGPUFragmentUniformData(commandBuffer, binding, blockData.data(), blockData.size());
    }
}
