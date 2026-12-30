#include "app.hpp"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "common.h"
#include "engine/core/logging.hpp"
#include "engine/graphics/geometry.hpp"
#include "engine/graphics/mesh.hpp"
#include "engine/graphics/renderer.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/camera.hpp"

#include <manifold/manifold.h>
#include <memory>
#include <spdlog.h>
#include <stdio.h>

// a list of vertices
static std::vector<float> verts = {
    -0.5f, -0.5f, 0.0f,  // 0: Bottom-Left
     0.5f, -0.5f, 0.0f,  // 1: Bottom-Right
     0.5f,  0.5f, 0.0f,  // 2: Top-Right
    -0.5f,  0.5f, 0.0f   // 3: Top-Left
};

static std::vector<float> colors = {
    1.0f, 0.0f, 0.0f, 1.0f,
    1.0f, 1.0f, 0.0f, 1.0f,
    1.0f, 0.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f
};

static std::vector<float> uvs = {
    0.0f, 0.0f,
    1.0f, 0.0f,
    1.0f, 1.0f,
    0.0f, 1.0f
};

static std::vector<float> normals = {
    0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 1.0f
};


static std::vector<uint32_t> indices = {
    0, 1, 2,  // First triangle (Bottom-Left -> Bottom-Right -> Top-Right)
    2, 3, 0   // Second triangle (Top-Right -> Top-Left -> Bottom-Left)};
};

void App::init(const char *windowTitle) {
	INIT_LOGGING();
	ENGINE_LOG_INFO("Starting Application {}", windowTitle);

	context.window =
	SDL_CreateWindow(windowTitle, 800, 600, SDL_WINDOW_RESIZABLE);
	context.renderer.init(context.window);

	std::shared_ptr<Shader> vertexShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.vert.spv");
	std::shared_ptr<Shader> fragmentShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.frag.spv");

	manifold::Manifold sphere = manifold::Manifold::Sphere(3.0f, {.segments = 16});
	manifold::Manifold cube = manifold::Manifold::Cube({2.0f, 2.0f, 10.0f}, true);
	cube = cube.Translate({0, -2.0f, 0.0f});
	manifold::Manifold combined = cube - sphere;

	testGeo = std::make_shared<BufferGeometry>(context.renderer.getContext());
	testGeo->fromManifold(combined, 45.0f);

	mesh = scene.createEntity("Mesh");
	scene.addComponent<Transform>(mesh);
	Mesh& mComp = scene.addComponent<Mesh>(mesh, Mesh(testGeo, {std::make_shared<Material>(vertexShader, fragmentShader)}));
	mComp.getMaterials()[0]->setBuiltinTransformData();

	PerspectiveCamera& cam = scene.addComponent<PerspectiveCamera>(scene.createEntity());
	cam.position.z = -10.0f;
}

void App::iterate() {
    Entity e = scene.getEntityByName("Mesh");
    Transform& transform = scene.getComponent<Transform>(e);
    transform.rotation = glm::rotate(transform.rotation, glm::radians(1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	context.renderer.render(scene);
}

SDL_AppResult App::handleEvent(SDL_Event &event) {
	if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
		return SDL_APP_SUCCESS;
	}
	return SDL_APP_CONTINUE;
}

void App::close() {
	testGeo->dispose();
	context.renderer.dispose();
	SDL_DestroyWindow(context.window);
}
