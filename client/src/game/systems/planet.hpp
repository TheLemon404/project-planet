#pragma once

#include "../../engine/scene/system.hpp"
#include <entt/entt.hpp>

namespace Game {

class PlanetSystem : public Engine::System {
public:
    void init(entt::registry& reg) override;
    void preDraw(entt::registry& reg) override;
    void postDraw(entt::registry& reg) override;
    void end(entt::registry& reg) override;
};

struct Planet {
public:

};

}
