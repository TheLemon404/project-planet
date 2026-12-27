#pragma once

#include <entt/entt.hpp>

namespace Engine {

class Entity {
	entt::entity handle;
	void* scene = nullptr;

public:
    Entity() : handle(entt::null) {}
	Entity(entt::entity handle, void* scene) : handle(handle), scene(scene) {}

	const entt::entity getHandle() const { return handle; }
};

}
