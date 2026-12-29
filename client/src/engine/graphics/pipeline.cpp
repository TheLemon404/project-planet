#include "pipeline.hpp"
#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "geometry.hpp"
#include "../core/logging.hpp"

#include <cstddef>

using namespace Engine;

RenderPipeline::RenderPipeline(RendererContext& rendererContext, BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader, PipelineSettings settings) : rendererContext(rendererContext) {
    SDL_GPURasterizerState rasterizerState{};
    rasterizerState.fill_mode = SDL_GPU_FILLMODE_FILL;
    rasterizerState.cull_mode = SDL_GPU_CULLMODE_BACK;
    rasterizerState.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;

	SDL_GPUGraphicsPipelineCreateInfo pipelineInfo{};
	pipelineInfo.vertex_shader = vertexShader->getHandle();
	pipelineInfo.fragment_shader = fragmentShader->getHandle();
	pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	pipelineInfo.rasterizer_state = rasterizerState;

	pipelineInfo.depth_stencil_state.enable_depth_test = settings.depthTest;
	pipelineInfo.depth_stencil_state.enable_depth_write = settings.depthWrite;
	pipelineInfo.depth_stencil_state.compare_op = settings.depthCompareOp;

	size_t numAttributeBuffers = geometry.getGPUBuffers().size();
	size_t numAttributes = geometry.getAttributes().size();

	SDL_GPUVertexBufferDescription vertexBufferDesc[numAttributeBuffers];

	size_t i = 0;
	for (const auto& attribute : geometry.getAttributes()) {
		vertexBufferDesc[i].slot = attribute.second.location;
		vertexBufferDesc[i].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
		vertexBufferDesc[i].instance_step_rate = 0;
		vertexBufferDesc[i].pitch = attribute.second.stride * sizeof(decltype(attribute.second.data)::value_type);
		i++;
	}

	pipelineInfo.vertex_input_state.num_vertex_buffers = numAttributeBuffers;
	pipelineInfo.vertex_input_state.vertex_buffer_descriptions = vertexBufferDesc;

	//for our vertex position attribute
	i = 0;
	SDL_GPUVertexAttribute vertexAttributes[numAttributes];
	for (const auto& attribute : geometry.getAttributes()) {
		vertexAttributes[i].buffer_slot = attribute.second.location;
		vertexAttributes[i].location = attribute.second.location;
		vertexAttributes[i].format = attribute.second.format;
		vertexAttributes[i].offset = 0;
		i++;
	}

	pipelineInfo.vertex_input_state.num_vertex_attributes = numAttributes;
	pipelineInfo.vertex_input_state.vertex_attributes = vertexAttributes;

	SDL_GPUColorTargetDescription colorTargetDesc[1];
	colorTargetDesc[0] = {};
	colorTargetDesc[0].format = SDL_GetGPUSwapchainTextureFormat(rendererContext.device, rendererContext.window);

	pipelineInfo.target_info.has_depth_stencil_target = true;
	pipelineInfo.target_info.depth_stencil_format = settings.depthFormat;
	pipelineInfo.target_info.num_color_targets = 1;
	pipelineInfo.target_info.color_target_descriptions = colorTargetDesc;

	handle = SDL_CreateGPUGraphicsPipeline(rendererContext.device, &pipelineInfo);
	ENGINE_ASSERT(handle);

	ENGINE_LOG_INFO("Pipeline created for shaders: {} {}", vertexShader->getShaderPath(), fragmentShader->getShaderPath());
}

void RenderPipeline::dispose() {
	if (handle) {
		SDL_ReleaseGPUGraphicsPipeline(rendererContext.device, handle);
		handle = nullptr;
	}
}
