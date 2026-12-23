#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <memory>


#include "../scene/scene.hpp"
#include "buffer.hpp"
#include "context.hpp"
#include "geometry.hpp"
#include "pipeline.hpp"


namespace Engine {

struct RendererSettings {
  bool anti_aliasing = false;
};

class Renderer {
  const RendererSettings settings;
  RendererContext context;

public:
  Renderer(const RendererSettings settings)
      : settings(settings), context({nullptr, nullptr}) {};

  void init(SDL_Window *window);
  void render(Scene& scene, RenderPipeline& testPipeline);
  void dispose();

  RendererContext& getContext() { return context; }
};

} // namespace Engine
