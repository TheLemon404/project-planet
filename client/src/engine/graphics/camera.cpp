#include "camera.hpp"
#include "ext/matrix_clip_space.hpp"
#include "ext/matrix_transform.hpp"
#include <iostream>

using namespace Engine;

constexpr glm::vec3 FORWARD = glm::vec3(0.0f, 0.0f, 1.0f);

void PerspectiveCamera::updateAspect(float aspect) {
	this->aspect = aspect;
}

void PerspectiveCamera::updateFov(float fov) {
	this->fov = fov;
}

glm::mat4 PerspectiveCamera::getProjectionMatrix() {
	glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, near, far);
	proj[1][1] *= -1.0f;
	return proj;
}

glm::mat4 PerspectiveCamera::getViewMatrix(const glm::vec3 up) {
    glm::vec3 target = position + (rotation * FORWARD);
	return glm::lookAt(position, target, up);
}
