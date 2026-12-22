#include "renderer.hpp"
#include "SDL3/SDL_gpu.h"
#include "geometry.hpp"
#include "pipeline.hpp"
#include "shader.hpp"
#include "../core/logging.hpp"

#include <stdio.h>

using namespace Engine;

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

static std::vector<uint32_t> indices = {
    0, 1, 2,  // First triangle (Bottom-Left -> Bottom-Right -> Top-Right)
    2, 3, 0   // Second triangle (Top-Right -> Top-Left -> Bottom-Left)};
};

void Renderer::init(SDL_Window *window) {
	context.window = window;
	context.device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
	ENGINE_ASSERT(context.device);

	ENGINE_ASSERT(SDL_ClaimWindowForGPUDevice(context.device, context.window));

	Shader vertexShader = Shader(context, "assets/shaders/vertex.spv");
	Shader fragmentShader = Shader(context, "assets/shaders/fragment.spv");

	testGeo = new BufferGeometry(context);
	testGeo->setAttribute("position", {0, verts, 3, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3});
	testGeo->setAttribute("color", {1, colors, 4, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4});
	testGeo->setIndices(indices);
	testPipeline = new RenderPipeline(context, *testGeo, vertexShader, fragmentShader);
}

void Renderer::render(std::shared_ptr<Scene> scene) {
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

	SDL_BindGPUGraphicsPipeline(renderPass, testPipeline->getHandle());

	//vertex buffers
	SDL_GPUBufferBinding bufferBindings[2];
	bufferBindings[0].buffer = testGeo->getGPUBuffer("position").getHandle();
	bufferBindings[0].offset = 0;
	bufferBindings[1].buffer = testGeo->getGPUBuffer("color").getHandle();
	bufferBindings[1].offset = 0;
	SDL_BindGPUVertexBuffers(renderPass, 0, bufferBindings, 2);

	//index buffer
	SDL_GPUBufferBinding indexBinding{};
	indexBinding.buffer = testGeo->getIndexBuffer().getHandle();
	indexBinding.offset = 0;
	SDL_BindGPUIndexBuffer(renderPass, &indexBinding, SDL_GPU_INDEXELEMENTSIZE_32BIT);

	SDL_DrawGPUIndexedPrimitives(renderPass, 6, 1, 0, 0, 0);

	SDL_EndGPURenderPass(renderPass);

	SDL_SubmitGPUCommandBuffer(commandBuffer);
}

void Renderer::dispose() {
	delete testGeo;
	delete testPipeline;

	SDL_DestroyGPUDevice(context.device);
}