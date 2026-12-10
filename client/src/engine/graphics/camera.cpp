#include "camera.hpp"
#include "ext/matrix_clip_space.hpp"
#include "ext/matrix_transform.hpp"

using namespace Engine;

constexpr glm::vec3 FORWARD = glm::vec3(0.0f, 0.0f, 1.0f);

glm::mat4 PerpectiveCamera::getProjectionMatrix() {
	return glm::perspective(fov, aspect, near, far);
}

glm::mat4 PerpectiveCamera::getViewMatrix(const glm::vec3 up) {
	return glm::lookAt(rotation * FORWARD, position, up);
}
