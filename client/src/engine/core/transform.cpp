#include "transform.hpp"

#include <iostream>

using namespace Engine;

void Transform::updateMatrix() {
    std::cout << "transform.position: " << position.x << ", " << position.y << ", " << position.z << std::endl;
    matrix = glm::translate(glm::identity<glm::mat4>(), position) *
             glm::mat4_cast(rotation) *
             glm::scale(glm::identity<glm::mat4>(), scale);
}
