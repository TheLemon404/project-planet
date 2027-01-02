#pragma once

#include <entt/entt.hpp>

namespace Engine {

class Entity {
	entt::entity handle;
	void* scene = nullptr;

public:
	Entity(entt::entity handle = entt::null, void* scene = nullptr) : handle(handle), scene(scene) {}

	const entt::entity getHandle() const { return handle; }

	const std::vector<Entity> getChildren() const;
	const bool hasParent() const;
	const Entity getParent() const;
};

}
