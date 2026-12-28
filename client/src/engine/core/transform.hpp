#pragma once

#include "ext/matrix_transform.hpp"
#include <glm.hpp>
#include <gtc/quaternion.hpp>

namespace Engine {

class Transform {

public:
    void updateMatrix();

    glm::mat4 matrix = glm::identity<glm::mat4>();
    glm::vec3 position = glm::vec3(0.0f);
    glm::quat rotation = glm::identity<glm::quat>();
    glm::vec3 scale = glm::vec3(1.0f);
};

}
