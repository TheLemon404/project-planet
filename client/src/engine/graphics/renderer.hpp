#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <memory>


#include "../scene/scene.hpp"
#include "context.hpp"
#include "geometry.hpp"
#include "pipeline.hpp"
#include "texture.hpp"


namespace Engine {

struct RendererSettings {
  bool anti_aliasing = false;
  glm::vec4 clearColor = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
};

class Renderer {
  const RendererSettings settings;
  RendererContext context;

  GPUTexture depthTexture;
  uint32_t depthTextureWidth = 0;
  uint32_t depthTextureHeight = 0;

  std::unordered_map<uint32_t, std::shared_ptr<RenderPipeline>> pipelineCache;

  uint32_t hashPipelineKey(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader);

public:
  Renderer(const RendererSettings settings)
      : settings(settings), context({nullptr, nullptr}), depthTexture(context) {};

  void init(SDL_Window *window);
  void render(Scene& scene);
  void dispose();

  RendererContext& getContext() { return context; }

  std::shared_ptr<RenderPipeline> getPipeline(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader, PipelineSettings settings = {});
  void disposeAndRemovePipeline(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader);
};

} // namespace Engine
