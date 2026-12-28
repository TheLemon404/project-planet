#pragma once

#include <memory>

#include "SDL3/SDL_gpu.h"
#include "ext/matrix_float4x4.hpp"
#include "ext/matrix_transform.hpp"
#include "shader.hpp"
#include "../core/logging.hpp"

namespace Engine {

class Material {
    std::shared_ptr<Shader> vertexShader;
    std::shared_ptr<Shader> fragmentShader;

    std::unordered_map<uint32_t, std::vector<uint8_t>> vertexShaderBlockData;
    std::unordered_map<uint32_t, std::vector<uint8_t>> fragmentShaderBlockData;

public:
	Material(std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader);

	std::shared_ptr<Shader> getVertexShader() { return vertexShader; }
	std::shared_ptr<Shader> getFragmentShader() { return fragmentShader; }

	void setBuiltinTransformData(
		glm::mat4 transform = glm::identity<glm::mat4>(),
		glm::mat4 view = glm::identity<glm::mat4>(),
		glm::mat4 projection = glm::identity<glm::mat4>());

	template<typename T>
	void setUniformMemberData(std::string name, const T& data, ShaderType shaderType) {
        std::unordered_map<uint32_t, std::vector<uint8_t>>& blockData = (shaderType == ShaderType::VERTEX) ? vertexShaderBlockData : fragmentShaderBlockData;
        std::shared_ptr<Shader> shader = (shaderType == ShaderType::VERTEX) ? vertexShader : fragmentShader;
        ENGINE_ASSERT(shader->getUniformMembers().contains(name));

        UniformMember member = shader->getUniformMembers().at(name);
        memcpy(blockData.at(member.binding).data() + member.absoluteOffset, &data, member.size);
	}

	void uploadUniformData(SDL_GPUCommandBuffer* commandBuffer);
};

}
