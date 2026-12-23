#include "geometry.hpp"
#include "buffer.hpp"
#include "../core/logging.hpp"

using namespace Engine;

void BufferGeometry::setAttribute(const std::string& name, VertexAttribute attribute) {
	if (attributes.find(name) != attributes.end()) {
		attributeBuffers.at(name).release();
		attributeBuffers.erase(name);
		attributes.erase(name);
	}

	GPUBuffer buffer = GPUBuffer(attribute.data.size() * sizeof(decltype(attribute.data)::value_type), rendererContext);
	buffer.upload(attribute.data.data(), attribute.data.size() * sizeof(decltype(attribute.data)::value_type));
	attributeBuffers.emplace(name, std::move(buffer));
	attributes.emplace(name, attribute);
}

VertexAttribute& BufferGeometry::getAttribute(const std::string& name) {
	ENGINE_ASSERT(attributes.find(name) != attributes.end());
	return attributes.at(name);
}

GPUBuffer& BufferGeometry::getGPUBuffer(const std::string& name) {
	ENGINE_ASSERT(attributeBuffers.find(name) != attributeBuffers.end());
	return attributeBuffers.at(name);
}

void BufferGeometry::removeAttribute(const std::string& name) {
	attributes.erase(name);
	attributeBuffers.at(name).release();
	attributeBuffers.erase(name);
}

void BufferGeometry::setIndices(std::vector<uint32_t>& indices) {
    if (indexBuffer) {
        indexBuffer->release();
    }
	indexBuffer = std::make_shared<GPUBuffer>(GPUBuffer(indices.size() * sizeof(uint32_t), rendererContext, SDL_GPU_BUFFERUSAGE_INDEX));
	indexBuffer->upload(indices.data(), indices.size() * sizeof(uint32_t));
	this->indices = indices;
}

void BufferGeometry::dispose() {
	for (auto& buffer : attributeBuffers) {
		if (buffer.second.getHandle()) {
			buffer.second.release();
		}
	}
	attributeBuffers.clear();
	attributes.clear();
	if (indexBuffer) {
		indexBuffer->release();
	}
}
