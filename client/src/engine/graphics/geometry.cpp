#include "geometry.hpp"
#include "buffer.hpp"
#include "../core/logging.hpp"

using namespace Engine;

void BufferGeometry::setAttribute(const std::string& name, VertexAttribute attribute) {
	if (attributes.find(name) != attributes.end()) {
		gpuBuffers.at(name).release();
		gpuBuffers.erase(name);
		attributes.erase(name);
	}

	GPUBuffer buffer = GPUBuffer(attribute.numElements * attribute.typeSize, rendererContext);
	buffer.upload(attribute.data, attribute.numElements * attribute.typeSize);
	gpuBuffers.emplace(name, std::move(buffer));
	attributes.emplace(name, attribute);
}

VertexAttribute& BufferGeometry::getAttribute(const std::string& name) {
	ENGINE_ASSERT(attributes.find(name) != attributes.end());
	return attributes.at(name);
}

GPUBuffer& BufferGeometry::getGPUBuffer(const std::string& name) {
	ENGINE_ASSERT(gpuBuffers.find(name) != gpuBuffers.end());
	return gpuBuffers.at(name);
}

void BufferGeometry::removeAttribute(const std::string& name) {
	attributes.erase(name);
	gpuBuffers.at(name).release();
	gpuBuffers.erase(name);
}

void BufferGeometry::setIndices(std::vector<uint32_t>& indices) {
	this->indices = indices;
}
