#include "material.hpp"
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

template<typename T>
void Material::setUniformMemberData(std::string name, const T& data, ShaderType shaderType) {
    std::shared_ptr<Shader> shader = (shaderType == ShaderType::VERTEX) ? vertexShader : fragmentShader;
    std::unordered_map<uint32_t, std::vector<uint8_t>>& blockData = (shaderType == ShaderType::VERTEX) ? vertexShaderBlockData : fragmentShaderBlockData;

    UniformMember member = shader->getUniformMembers().at(name);
    memcpy(blockData.at(member.binding).data() + member.absoluteOffset, &data, member.size);
}
