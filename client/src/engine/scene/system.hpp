#pragma once

namespace Engine {

class System {
public:
    virtual void init() = 0;
    virtual void preDraw() = 0;
    virtual void postDraw() = 0;
    virtual void end() = 0;
};

}
