#include "pipeline.hpp"
#include "SDL3/SDL_gpu.h"
#include "context.hpp"
#include "geometry.hpp"
#include "../core/logging.hpp"

#include <cstddef>

using namespace Engine;

RenderPipeline::RenderPipeline(RendererContext& rendererContext, Shader& vertexShader, Shader& fragmentShader) : rendererContext(rendererContext) {
	SDL_GPUGraphicsPipelineCreateInfo pipelineInfo{};
	pipelineInfo.vertex_shader = vertexShader.getHandle();
	pipelineInfo.fragment_shader = fragmentShader.getHandle();
	pipelineInfo.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;

	SDL_GPUVertexBufferDescription vertexBufferDesc[1];
	vertexBufferDesc[0].slot = 0;
	vertexBufferDesc[0].input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
	vertexBufferDesc[0].instance_step_rate = 0;
	vertexBufferDesc[0].pitch = sizeof(Vertex);

	pipelineInfo.vertex_input_state.num_vertex_buffers = 1;
	pipelineInfo.vertex_input_state.vertex_buffer_descriptions = vertexBufferDesc;

	//for our vertex position attribute
	SDL_GPUVertexAttribute vertexAttributes[2];
	vertexAttributes[0].buffer_slot = 0;
	vertexAttributes[0].location = 0;
	vertexAttributes[0].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
	vertexAttributes[0].offset = 0;

	//for our vertex color attribute
	vertexAttributes[1].buffer_slot = 0;
	vertexAttributes[1].location = 1;
	vertexAttributes[1].format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
	vertexAttributes[1].offset = sizeof(float) * 3;

	pipelineInfo.vertex_input_state.num_vertex_attributes = 2;
	pipelineInfo.vertex_input_state.vertex_attributes = vertexAttributes;

	SDL_GPUColorTargetDescription colorTargetDesc[1];
	colorTargetDesc[0] = {};
	colorTargetDesc[0].format = SDL_GetGPUSwapchainTextureFormat(rendererContext.device, rendererContext.window);
	
	pipelineInfo.target_info.num_color_targets = 1;
	pipelineInfo.target_info.color_target_descriptions = colorTargetDesc;

	handle = SDL_CreateGPUGraphicsPipeline(rendererContext.device, &pipelineInfo);
	ENGINE_ASSERT(handle);

	vertexShader.release();
	fragmentShader.release();
}

void RenderPipeline::release() {
	SDL_ReleaseGPUGraphicsPipeline(rendererContext.device, handle);
}
