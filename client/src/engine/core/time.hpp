#pragma once

#include <cstdint>
namespace Engine {

class Time {
    uint64_t lastTime = 0;
    uint64_t currentTime = 0;
    double frequency = 1.0f;

    bool spikeProtection = true;
    const double spikeClamp = 0.05f;
public:
    Time(bool spikeProtection = true, const double spikeClamp = 0.05f) : spikeClamp(spikeClamp), spikeProtection(spikeProtection) {}

    void setFrequency(double frequency) {
        this->frequency = frequency;
    }

    void update(uint64_t currentTime) {
        lastTime = this->currentTime;
        this->currentTime = currentTime;
    }

    double getDeltaTime() const {
        double deltaTime = static_cast<double>(currentTime - lastTime) / frequency;
        return spikeProtection ? (deltaTime < spikeClamp ? deltaTime : spikeClamp) : deltaTime;
    }

    double getTime() const {
        return static_cast<double>(currentTime) / frequency;
    }

    double getLastTime() const {
        return static_cast<double>(lastTime) / frequency;
    }

    double getFrequency() const {
        return frequency;
    }
};

}
