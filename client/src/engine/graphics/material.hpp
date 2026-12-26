#pragma once

#include <memory>

#include "shader.hpp"

namespace Engine {

class Material {
    std::shared_ptr<Shader> vertexShader;
    std::shared_ptr<Shader> fragmentShader;

public:
	Material(std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader)
		: vertexShader(vertexShader), fragmentShader(fragmentShader) {}

	std::shared_ptr<Shader> getVertexShader() { return vertexShader; }
	std::shared_ptr<Shader> getFragmentShader() { return fragmentShader; }
};

}
