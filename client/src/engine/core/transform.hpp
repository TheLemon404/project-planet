#pragma once

#include "ext/matrix_transform.hpp"
#include <glm.hpp>
#include <gtc/quaternion.hpp>
#include <vector>

namespace Engine {

class Transform {
    uint32_t parentHandle = 0;
    std::vector<uint32_t> childrenHandles;

public:
    void updateMatrix();

    glm::mat4 matrix = glm::identity<glm::mat4>();
    glm::vec3 position = glm::vec3(0.0f);
    glm::quat rotation = glm::identity<glm::quat>();
    glm::vec3 scale = glm::vec3(1.0f);

    std::vector<uint32_t>& getChildrenHandles() {
        return childrenHandles;
    }

    void addChild(uint32_t childHandle) {
        childrenHandles.push_back(childHandle);
    }

    uint32_t getParentHandle() const {
        return parentHandle;
    }

    void setParentHandle(uint32_t parentHandle) {
        this->parentHandle = parentHandle;
    }
};

}
