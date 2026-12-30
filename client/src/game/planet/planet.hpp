#pragma once

#include "../../engine/scene/system.hpp"

namespace Game {

class PlanetSystem : public Engine::System {
public:
    void init() override;
    void preDraw() override;
    void postDraw() override;
    void end() override;
};

struct Planet {
public:

};

}
