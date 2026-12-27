#include "material.hpp"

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
