#include "app.hpp"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_video.h"
#include "common.h"
#include "engine/core/logging.hpp"
#include "engine/graphics/geometry.hpp"
#include "engine/graphics/mesh.hpp"
#include "engine/graphics/renderer.hpp"
#include "engine/graphics/shader.hpp"
#include "engine/graphics/camera.hpp"
#include "game/systems/planet.hpp"

#include <manifold/manifold.h>
#include <memory>
#include <spdlog.h>
#include <stdio.h>

void App::init(const char *windowTitle) {
	INIT_LOGGING();
	ENGINE_LOG_INFO("Starting Application {}", windowTitle);

	context.window =
	SDL_CreateWindow(windowTitle, 800, 600, SDL_WINDOW_RESIZABLE);
	context.renderer.init(context.window);

	applicationTime.setFrequency(static_cast<double>(SDL_GetPerformanceFrequency()));

	std::shared_ptr<Shader> vertexShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.vert.spv");
	std::shared_ptr<Shader> fragmentShader = Shader::getOrCreate(context.renderer.getContext(), "assets/shaders/flat.frag.spv");

	scene.addComponent<Game::Planet>(scene.createEntity("Planet"));

	PerspectiveCamera& cam = scene.addComponent<PerspectiveCamera>(scene.createEntity());
	cam.position.z = -10.0f;

	scene.addSystem<Game::PlanetSystem>(context);

	scene.init();
}

void App::iterate() {
	applicationTime.update(SDL_GetPerformanceCounter());

    scene.preDraw(applicationTime);
	context.renderer.render(scene);
    scene.postDraw(applicationTime);
}

SDL_AppResult App::handleEvent(SDL_Event &event) {
	if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
		return SDL_APP_SUCCESS;
	}
	return SDL_APP_CONTINUE;
}

void App::close() {
	scene.end();

	context.renderer.dispose();
	SDL_DestroyWindow(context.window);
}
