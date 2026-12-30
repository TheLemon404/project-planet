#pragma once

#include <entt/entt.hpp>

namespace Engine {

class System {
public:
    virtual void init(entt::registry& reg) = 0;
    virtual void preDraw(entt::registry& reg) = 0;
    virtual void postDraw(entt::registry& reg) = 0;
    virtual void end(entt::registry& reg) = 0;
};

}
