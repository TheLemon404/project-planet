#include "planet.hpp"
#include "../../engine/graphics/mesh.hpp"

using namespace Game;

void PlanetSystem::init(entt::registry& reg) {
    ENGINE_LOG_INFO("Num entities on init with mesh: {}", reg.view<Engine::Mesh>().size());
}

void PlanetSystem::preDraw(entt::registry& reg) {
}

void PlanetSystem::postDraw(entt::registry& reg) {
}

void PlanetSystem::end(entt::registry& reg) {
}
