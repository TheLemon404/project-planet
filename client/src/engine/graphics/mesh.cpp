#include "mesh.hpp"

using namespace Engine;

void Mesh::disposeResources() {
    geometry->dispose();
    for (auto& material : materials) {
        material->getVertexShader()->dispose();
        material->getFragmentShader()->dispose();
    }
}
