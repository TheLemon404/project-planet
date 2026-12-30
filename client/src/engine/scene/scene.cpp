#include "scene.hpp"

using namespace Engine;

void Scene::init() {
    for (auto& [hash, system] : systems) {
        system->init(registry);
    }
}

void Scene::preDraw() {
    for (auto& [hash, system] : systems) {
        system->preDraw(registry);
    }
}

void Scene::postDraw() {
    for (auto& [hash, system] : systems) {
        system->postDraw(registry);
    }
}

void Scene::end() {
    for (auto& [hash, system] : systems) {
        system->end(registry);
    }
}
