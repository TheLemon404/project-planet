#pragma once

#include <glm.hpp>
#include <gtc/quaternion.hpp>

namespace Engine {

class Camera {
protected:
	glm::vec3 position;
	glm::quat rotation;
	
public:
	virtual glm::mat4 getProjectionMatrix() = 0;
	virtual glm::mat4 getViewMatrix(glm::vec3 up) = 0;
};

class PerpectiveCamera : public Camera {
public:
	float fov;
	float aspect;
	float near;
	float far;
	
	glm::mat4 getProjectionMatrix() override;
	glm::mat4 getViewMatrix(const glm::vec3 up) override;
};

}
