#pragma once

#include "geometry.hpp"
#include "material.hpp"
#include <vector>

namespace Engine {
    
class Mesh {
    std::vector<std::shared_ptr<Material>> materials;
    BufferGeometry& geometry;
    
public:
    Mesh(BufferGeometry& geometry, std::vector<std::shared_ptr<Material>>& materials)
        : geometry(geometry), materials(materials) {}
};

}
