#pragma once

#include "../../engine/scene/system.hpp"
#include "../../app.hpp"
#include "manifold/manifold.h"
#include <entt/entt.hpp>

namespace Game {

class PlanetSystem : public Engine::System {
    AppContext& context;

    manifold::Manifold warpAroundCenter(manifold::Manifold& manifold, glm::vec3 center, float radius);

public:
    PlanetSystem(AppContext& context) : context(context) {}

    void init(entt::registry& reg) override;
    void preDraw(entt::registry& reg, Time& time) override;
    void postDraw(entt::registry& reg, Time& time) override;
    void end(entt::registry& reg) override;
};

struct Planet {
public:
    float radius = 1.0f;
};

}
