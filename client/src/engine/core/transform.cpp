#include "transform.hpp"

#include <iostream>

using namespace Engine;

void Transform::updateMatrix() {
    matrix = glm::translate(glm::identity<glm::mat4>(), position) *
             glm::mat4_cast(rotation) *
             glm::scale(glm::identity<glm::mat4>(), scale);
}
