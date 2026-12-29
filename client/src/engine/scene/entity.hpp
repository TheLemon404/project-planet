#pragma once

#include <entt/entt.hpp>

namespace Engine {

class Entity {
    std::string name = "";
	entt::entity handle;
	void* scene = nullptr;

public:
	Entity(entt::entity handle = entt::null, void* scene = nullptr, std::string name = "") : name(name), handle(handle), scene(scene) {}

	const entt::entity getHandle() const { return handle; }
	const std::string& getName() const { return name; }
};

}
