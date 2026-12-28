#include "camera.hpp"
#include "ext/matrix_clip_space.hpp"
#include "ext/matrix_transform.hpp"
#include <iostream>

using namespace Engine;

constexpr glm::vec3 FORWARD = glm::vec3(0.0f, 0.0f, 1.0f);

glm::mat4 Camera::getViewMatrix(const glm::vec3 up) {
    glm::vec3 target = position + (rotation * FORWARD);
	return glm::lookAt(position, target, up);
}

glm::mat4 OrthographicCamera::getProjectionMatrix() {
	glm::mat4 ortho = glm::ortho(left * aspect, right * aspect, bottom, top, near, far);
	ortho[1][1] *= -1.0f;
	return ortho;
}

glm::mat4 PerspectiveCamera::getProjectionMatrix() {
	glm::mat4 proj = glm::perspective(glm::radians(fov), aspect, near, far);
	proj[1][1] *= -1.0f;
	return proj;
}
