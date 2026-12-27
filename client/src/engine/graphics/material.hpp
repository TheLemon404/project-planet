#pragma once

#include <memory>

#include "shader.hpp"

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

	template<typename T>
	void setUniformMemberData(std::string name, const T& data, ShaderType shaderType);
};

}
