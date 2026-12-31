#pragma once

#include "geometry.hpp"
#include "material.hpp"
#include <vector>

namespace Engine {

class Mesh {
    std::vector<std::shared_ptr<Material>> materials;
    std::shared_ptr<BufferGeometry> geometry;

public:
    Mesh(std::shared_ptr<BufferGeometry> geometry, std::vector<std::shared_ptr<Material>> materials)
        : geometry(geometry), materials(materials) {
            ENGINE_ASSERT(materials.size() > 0);
            for (auto material : materials) {
                material->setBuiltinTransformData();
            }
        }

    std::shared_ptr<BufferGeometry> getGeometry() const { return geometry; }
    std::vector<std::shared_ptr<Material>> getMaterials() const { return materials; }

    void disposeResources();
};

}
