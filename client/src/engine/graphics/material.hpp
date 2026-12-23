#pragma once

#include <memory>

#include "shader.hpp"

namespace Engine {
    
class Material {
    Shader& vertexShader;
    Shader& fragmentShader;
    
public:
	Material(Shader& vertexShader, Shader& fragmentShader)
		: vertexShader(vertexShader), fragmentShader(fragmentShader) {}
};

}