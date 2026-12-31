#include "planet.hpp"
#include "../../engine/graphics/mesh.hpp"
#include "ext/quaternion_transform.hpp"

using namespace Game;

void PlanetSystem::init(entt::registry& reg) {
    for (entt::entity entity : reg.view<Planet>()) {
        std::shared_ptr<BufferGeometry> geometry = std::make_shared<BufferGeometry>(context.renderer.getContext());
        std::shared_ptr<Shader> vertexShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.vert.spv");
        std::shared_ptr<Shader> fragmentShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.frag.spv");
        std::shared_ptr<Material> material = std::make_shared<Material>(vertexShader, fragmentShader);

        manifold::Manifold sphere = manifold::Manifold::Sphere(3.0f, {.segments = 64});

        geometry->fromManifold(sphere);

        reg.emplace<Transform>(entity);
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
