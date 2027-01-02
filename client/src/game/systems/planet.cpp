#include "planet.hpp"
#include "../../engine/graphics/mesh.hpp"
#include "ext/matrix_float3x3.hpp"
#include "ext/quaternion_transform.hpp"
#include "geometric.hpp"
#include "manifold/manifold.h"
#include "manifold/mesh.h"
#include <cstdlib>
#include <fstream>

using namespace Game;

manifold::Manifold PlanetSystem::warpAroundCenter(manifold::Manifold& manifold, glm::vec3 center, float radius) {
    manifold::vec3 c = manifold.Centroid();
    glm::vec3 manifoldCenter = {c.x, c.y, c.z};
    glm::vec3 direction = glm::normalize(manifoldCenter - center);

    return manifold.Warp([manifoldCenter, direction, radius](manifold::vec3& v) {
        float magnitude = v.y;
        float angle = sqrt(v.x * v.x + v.z * v.z) / radius;
        glm::vec3 axis = glm::cross(manifoldCenter, {v.x, v.y, v.z});
        glm::mat3 rot = glm::mat3(glm::rotate(glm::mat4(1.0f), angle, axis));
        glm::vec3 finalVertex = rot * (magnitude * glm::normalize(manifoldCenter));
        v.x = finalVertex.x;
        v.y = finalVertex.y;
        v.z = finalVertex.z;
    });
}

void PlanetSystem::init(entt::registry& reg) {
    for (entt::entity entity : reg.view<Planet>()) {
        Planet& planetComponent = reg.get<Planet>(entity);
        Transform& transform = reg.emplace<Transform>(entity);

        std::shared_ptr<BufferGeometry> geometry = std::make_shared<BufferGeometry>(context.renderer.getContext());
        std::shared_ptr<Shader> vertexShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.vert.spv");
        std::shared_ptr<Shader> fragmentShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.frag.spv");
        std::shared_ptr<Material> material = std::make_shared<Material>(vertexShader, fragmentShader);

        manifold::Manifold sphere = manifold::Manifold::Sphere(3.0f, {.segments = 64});

        manifold::Manifold planet = sphere;
        std::ifstream brush("assets/meshes/planet/brushes/mountain.obj");
        manifold::Manifold mountainBrush = manifold::ReadOBJ(brush);
        mountainBrush = mountainBrush.Scale({0.15, 0.15, 0.15});
        mountainBrush = mountainBrush.Translate({0, 3.0f, 0});
        mountainBrush = warpAroundCenter(mountainBrush, transform.position, planetComponent.radius);

        for (size_t i = 0; i < 7; i++) {
            mountainBrush = mountainBrush.Rotate(rand(), rand(), rand());
            planet += mountainBrush;
        }

        brush.close();
        brush = std::ifstream("assets/meshes/planet/brushes/crack_brush_01.obj");
        manifold::Manifold crackBrush = manifold::ReadOBJ(brush);
        crackBrush = crackBrush.Scale({0.05, 0.1, 0.05});
        crackBrush = crackBrush.Translate({0, 3.5f, 0});
        crackBrush = warpAroundCenter(crackBrush, transform.position, planetComponent.radius);

        for (size_t i = 0; i < 7; i++) {
            crackBrush = crackBrush.Rotate(rand(), rand(), rand());
            planet -= crackBrush;
        }

        brush.close();

        geometry->fromManifold(planet, 15);

        reg.emplace<Mesh>(entity, Mesh(geometry, {material}));
    }
}

void PlanetSystem::preDraw(entt::registry& reg, Time& time) {
    for (entt::entity planet : reg.view<Planet>()) {
        Transform& transform = reg.get<Transform>(planet);
        transform.rotation = glm::rotate(transform.rotation, 1.0f * (float)time.getDeltaTime(), glm::vec3(0.0f, 1.0f, 0.0f));
    }
}

void PlanetSystem::postDraw(entt::registry& reg, Time& time) {
}

void PlanetSystem::end(entt::registry& reg) {
    for (entt::entity planet : reg.view<Planet>()) {
        reg.get<Mesh>(planet).disposeResources();
    }
}
