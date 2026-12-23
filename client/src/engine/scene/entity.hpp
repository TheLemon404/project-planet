#pragma once

#include <entt/entt.hpp>

class Entity {
	entt::entity handle;

public:
	Entity() : handle(entt::null) {}
	Entity(entt::entity handle) : handle(handle) {}

	const entt::entity getHandle() const { return handle; }
};
