#include "planet.hpp"
#include "../../engine/graphics/mesh.hpp"
#include "ext/quaternion_transform.hpp"

using namespace Game;

void PlanetSystem::init(entt::registry& reg) {
    for (entt::entity entity : reg.view<Planet>()) {
        std::shared_ptr<Engine::BufferGeometry> geometry = std::make_shared<Engine::BufferGeometry>(context.renderer.getContext());
        std::shared_ptr<Shader> vertexShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.vert.spv");
        std::shared_ptr<Shader> fragmentShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.frag.spv");
        std::shared_ptr<Material> material = std::make_shared<Material>(vertexShader, fragmentShader);

        manifold::Manifold sphere = manifold::Manifold::Sphere(3.0f, {.segments = 16});
        manifold::Manifold cube = manifold::Manifold::Cube({2.0f, 2.0f, 2.0f}, true);
        cube = cube.Translate({0, -2.0f, 0.0f});
        manifold::Manifold combined = cube + sphere;

        geometry->fromManifold(combined);

        reg.emplace<Transform>(entity);
        reg.emplace<Mesh>(entity, Mesh(geometry, {material}));
    }
}

void PlanetSystem::preDraw(entt::registry& reg) {
    for (entt::entity planet : reg.view<Planet>()) {
        Transform& transform = reg.get<Transform>(planet);
        transform.rotation = glm::rotate(transform.rotation, 0.1f, glm::vec3(0.0f, 1.0f, 0.0f));
    }
}

void PlanetSystem::postDraw(entt::registry& reg) {
}

void PlanetSystem::end(entt::registry& reg) {
    for (entt::entity planet : reg.view<Planet>()) {
        reg.get<Mesh>(planet).disposeResources();
    }
}
