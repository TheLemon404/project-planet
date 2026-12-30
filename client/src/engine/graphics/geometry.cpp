#include "geometry.hpp"
#include "buffer.hpp"
#include "../core/logging.hpp"
#include "manifold/common.h"

using namespace Engine;

void BufferGeometry::fromManifold(manifold::Manifold& manifold, float normalScale) {
    ENGINE_ASSERT(manifold.NumVert() > 0);

    manifold = manifold.CalculateNormals(normalScale);
    manifold::MeshGL glMesh = manifold.GetMeshGL();

    std::vector<float> vertices(glMesh.NumVert() * 3);
    std::vector<float> colors(glMesh.NumVert() * 4);
    std::vector<float> normals(glMesh.NumVert() * 3);
    std::vector<float> uvs(glMesh.NumVert() * 2);
    std::vector<uint32_t> indices(glMesh.NumTri() * 3);

    for (size_t i = 0; i < glMesh.NumVert(); i++) {
        size_t offset = i * glMesh.numProp;
        const float* v = &glMesh.vertProperties[offset];
        vertices[i * 3] = v[0];
        vertices[i * 3 + 1] = v[1];
        vertices[i * 3 + 2] = v[2];
        const float* n = &glMesh.vertProperties[offset + 3];
        normals[i * 3] = n[0];
        normals[i * 3 + 1] = n[1];
        normals[i * 3 + 2] = n[2];
        //user defined
        colors[i * 4] = 1.0f;
        colors[i * 4 + 1] = 1.0f;
        colors[i * 4 + 2] = 1.0f;
        colors[i * 4 + 3] = 1.0f;
        //user defined
        uvs[i * 2] = 0.0f;
        uvs[i * 2 + 1] = 0.0f;
    }

    for (size_t i = 0; i < glMesh.NumTri(); i++) {
        size_t offset = i * 3;
        const uint32_t* tri = &glMesh.triVerts[offset];
        indices[i * 3] = tri[0];
        indices[i * 3 + 1] = tri[1];
        indices[i * 3 + 2] = tri[2];
    }

    setAttribute("position", { 0, vertices, 3 });
    setAttribute("normal", { 1, colors, 4 });
    setAttribute("color", { 2, normals, 3 });
    setAttribute("uv", { 3, uvs, 2 });
    setIndices(indices);
}

void BufferGeometry::setAttribute(const std::string& name, VertexAttribute attribute) {
    ENGINE_ASSERT(attribute.data.size() > 0);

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
