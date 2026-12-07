#include "renderer.hpp"
#include "SDL3/SDL_gpu.h"
#include <stdio.h>

void Renderer::init(SDL_Window *window) {
	context.window = window;
	context.device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
	if (!context.device) {
	// todo throw error
	}

	if (!SDL_ClaimWindowForGPUDevice(context.device, context.window)) {
	// todo throw error
	}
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
	//drawing logic here
	SDL_EndGPURenderPass(renderPass);
	
	SDL_SubmitGPUCommandBuffer(commandBuffer);
}

void Renderer::dispose() { 
	SDL_DestroyGPUDevice(context.device);
}
