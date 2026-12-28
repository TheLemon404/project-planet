#pragma once

#include <glm.hpp>
#include <gtc/quaternion.hpp>

namespace Engine {

class Camera {
protected:
	glm::vec3 position = glm::vec3(0, 0, -1.0f);
	glm::quat rotation = glm::identity<glm::quat>();

public:
	virtual glm::mat4 getProjectionMatrix() = 0;
	virtual glm::mat4 getViewMatrix(glm::vec3 up) = 0;
};

class PerspectiveCamera : public Camera {
public:
	float fov = 70.0f;
	float aspect = 16.0f / 9.0f;
	float near = 0.1f;
	float far = 100.0f;

	void updateAspect(float aspect);
	void updateFov(float fov);
	glm::mat4 getProjectionMatrix() override;
	glm::mat4 getViewMatrix(const glm::vec3 up) override;
};

}
