#include "renderer.hpp"
#include "SDL3/SDL_gpu.h"
#include "buffer.hpp"
#include "geometry.hpp"
#include "pipeline.hpp"
#include "shader.hpp"
#include <stdio.h>

// a list of vertices
static Vertex vertices[]
{
    {{0.0f, 0.5f, 0.0f}, {1.0f, 0.0f, 0.0f, 1.0f}},     // top vertex
    {{-0.5f, -0.5f, 0.0f}, {1.0f, 1.0f, 0.0f, 1.0f}},   // bottom left vertex
    {{0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 1.0f, 1.0f}}     // bottom right vertex
};


void Renderer::init(SDL_Window *window) {
	context.window = window;
	context.device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
	if (!context.device) {
	// todo throw error
	}

	if (!SDL_ClaimWindowForGPUDevice(context.device, context.window)) {
	// todo throw error
	}

	Shader vertexShader = Shader(*this, ShaderType::VERTEX, "assets/shaders/vertex.spv");
	Shader fragmentShader = Shader(*this, ShaderType::FRAGMENT, "assets/shaders/fragment.spv");

	testPipeline = new RenderPipeline(*this, vertexShader, fragmentShader);
	testBuffer = new GPUBuffer(sizeof(Vertex) * 3, *this);
	((GPUBuffer*)testBuffer)->upload(vertices, sizeof(Vertex) * 3);
}

void Renderer::render() {
	SDL_GPUCommandBuffer *commandBuffer = SDL_AcquireGPUCommandBuffer(context.device);
	
	SDL_GPUTexture* swapchainTexture = nullptr;
	uint32_t width, height;
	SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, context.window, &swapchainTexture, &width, &height);
	if (!swapchainTexture) {
		SDL_SubmitGPUCommandBuffer(commandBuffer);
		return;
	}
	
	//clear color
	SDL_GPUColorTargetInfo colorTargetInfo{};
	colorTargetInfo.clear_color = {255/255.0f, 219/255.0f, 187/255.0f, 255/255.0f};
	colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
	colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
	colorTargetInfo.texture = swapchainTexture;
	
	SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer, &colorTargetInfo, 1, nullptr);
	if (!renderPass) {
		SDL_SubmitGPUCommandBuffer(commandBuffer);
		return;
	}

	SDL_BindGPUGraphicsPipeline(renderPass, ((RenderPipeline*)testPipeline)->getHandle());
	SDL_GPUBufferBinding bufferBindings[1];
	bufferBindings[0].buffer = ((GPUBuffer*)testBuffer)->getHandle();
	bufferBindings[0].offset = 0;
	SDL_BindGPUVertexBuffers(renderPass, 0, bufferBindings, 1);

	SDL_DrawGPUPrimitives(renderPass, 3, 1, 0, 0);
	
	SDL_EndGPURenderPass(renderPass);
	
	SDL_SubmitGPUCommandBuffer(commandBuffer);
}

void Renderer::dispose() { 
	delete (GPUBuffer*)testBuffer;
	delete (RenderPipeline*)testPipeline;
	
	SDL_DestroyGPUDevice(context.device);
}
