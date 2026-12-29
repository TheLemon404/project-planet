#pragma once

#include <glm.hpp>
#include <gtc/quaternion.hpp>

namespace Engine {

class Camera {
protected:
    float aspect = 1.0f;

public:
	glm::vec3 position = glm::vec3(0, 0, -1.0f);
	glm::quat rotation = glm::identity<glm::quat>();

   	void updateAspect(float aspect) {
		this->aspect = aspect;
	}

	virtual glm::mat4 getProjectionMatrix() = 0;
	glm::mat4 getViewMatrix(glm::vec3 up);
};

class OrthographicCamera : public Camera {
public:
	float left = -1.0f;
	float right = 1.0f;
	float bottom = -1.0f;
	float top = 1.0f;
	float near = 0.1f;
	float far = 100.0f;

	glm::mat4 getProjectionMatrix() override;
};

class PerspectiveCamera : public Camera {
public:
	float fov = 70.0f;
	float near = 0.1f;
	float far = 100.0f;

	void updateFov(float fov) {
		this->fov = fov;
	}

	glm::mat4 getProjectionMatrix() override;
};

}
