#include "scene.hpp"

using namespace Engine;

void Scene::init() {
    for (auto& [hash, system] : systems) {
        system->init(registry);
    }
}

void Scene::preDraw(Time& time) {
    for (auto& [hash, system] : systems) {
        system->preDraw(registry, time);
    }
}

void Scene::postDraw(Time& time) {
    for (auto& [hash, system] : systems) {
        system->postDraw(registry, time);
    }
}

void Scene::end() {
    for (auto& [hash, system] : systems) {
        system->end(registry);
    }
}
