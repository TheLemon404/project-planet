#pragma once

#include "buffer.hpp"
#include "context.hpp"
#include <glm.hpp>
#include <map>
#include <string>

namespace Engine {

struct Vertex {
	glm::vec3 position;
	glm::vec4 color;
};

struct VertexAttribute {
	size_t location;
	void* data;
	size_t numElements;
	size_t typeSize;
	size_t stride;
	SDL_GPUVertexElementFormat format;
};

class BufferGeometry {
	std::map<std::string, GPUBuffer> gpuBuffers;
	std::map<std::string, VertexAttribute> attributes;
	std::vector<uint32_t> indices;

	RendererContext& rendererContext;

public:
	BufferGeometry(RendererContext& rendererContext) : rendererContext(rendererContext) {}

	std::map<std::string, VertexAttribute>& getAttributes() { return attributes; }
	std::map<std::string, GPUBuffer>& getGPUBuffers() { return gpuBuffers; }

	void setAttribute(const std::string& name, VertexAttribute attribute);
	VertexAttribute& getAttribute(const std::string& name);
	GPUBuffer& getGPUBuffer(const std::string& name);
	void removeAttribute(const std::string& name);
	void setIndices(std::vector<uint32_t>& indices);
};

}
