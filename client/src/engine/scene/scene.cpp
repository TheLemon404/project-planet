#include "scene.hpp"

using namespace Engine;

void Scene::init() {
    for (auto& [hash, system] : systems) {
        system->init();
    }
}

void Scene::preDraw() {
    for (auto& [hash, system] : systems) {
        system->preDraw();
    }
}

void Scene::postDraw() {
    for (auto& [hash, system] : systems) {
        system->postDraw();
    }
}

void Scene::end() {
    for (auto& [hash, system] : systems) {
        system->end();
    }
}
