#pragma once

#include "../core/logging.hpp"
#include "buffer.hpp"
#include "context.hpp"
#include "manifold/manifold.h"
#include <glm.hpp>
#include <map>
#include <string>
#include <memory>
#include <vector>

namespace Engine {

struct Vertex {
	glm::vec3 position;
	glm::vec4 color;
};

struct VertexAttribute {
	size_t location;
	std::vector<float> data;
	size_t stride;
	SDL_GPUVertexElementFormat format;

	VertexAttribute(size_t location, std::vector<float>& data, size_t stride)
		: location(location), data(data), stride(stride) {
		switch (stride) {
		    case 1: format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT; break;
		    case 2: format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2; break;
			case 3: format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3; break;
			case 4: format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4; break;
			default: format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4; break;
		}
		}
};

class BufferGeometry {
	std::map<std::string, GPUBuffer> attributeBuffers;
	std::map<std::string, VertexAttribute> attributes;
	std::shared_ptr<GPUBuffer> indexBuffer;
	std::vector<uint32_t> indices;

	RendererContext& rendererContext;

public:
	BufferGeometry(RendererContext& rendererContext) : rendererContext(rendererContext) {}
	~BufferGeometry() { dispose(); }

	void fromManifold(manifold::Manifold& manifold, float normalScale = 0.0f);

	std::map<std::string, VertexAttribute>& getAttributes() { return attributes; }
	std::map<std::string, GPUBuffer>& getGPUBuffers() { return attributeBuffers; }

	void setAttribute(const std::string& name, VertexAttribute attribute);
	VertexAttribute& getAttribute(const std::string& name);
	GPUBuffer& getGPUBuffer(const std::string& name);
	void removeAttribute(const std::string& name);
	void setIndices(std::vector<uint32_t>& indices);
	GPUBuffer& getIndexBuffer() { return *indexBuffer; }

	size_t numIndices() { return indices.size(); }
	size_t numEntries(std::string& name) {
	    ENGINE_ASSERT(attributes.contains(name));
		return attributes.at(name).data.size() / attributes.at(name).stride;
	}

	void dispose();
};

}
