#include "renderer.hpp"
#include "SDL3/SDL_gpu.h"
#include "camera.hpp"
#include "geometry.hpp"
#include "mesh.hpp"
#include "pipeline.hpp"
#include "shader.hpp"
#include "../core/logging.hpp"
#include "texture.hpp"

#include <stdio.h>

using namespace Engine;

constexpr glm::vec3 GLOBAL_UP = glm::vec3(0.0f, 1.0f, 0.0f);

uint32_t Renderer::hashPipelineKey(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader) {
    uint32_t hash = 0;
    hash ^= geometry.getIndexBuffer().getSize();
    hash ^= std::hash<std::shared_ptr<Shader>>()(vertexShader);
    hash ^= std::hash<std::shared_ptr<Shader>>()(fragmentShader);
    return hash;
}

SDL_GPUTextureFormat getSupportedDepthFormat(SDL_GPUDevice* device) {
    SDL_GPUTextureFormat candidates[] = {
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
        SDL_GPU_TEXTUREFORMAT_D24_UNORM,
        SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT,
        SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT,
        SDL_GPU_TEXTUREFORMAT_D16_UNORM
    };

    for (SDL_GPUTextureFormat format : candidates) {
        if (SDL_GPUTextureSupportsFormat(
                device,
                format,
                SDL_GPU_TEXTURETYPE_2D,
                SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)) {
            return format;
        }
    }
    return SDL_GPU_TEXTUREFORMAT_INVALID;
}

void Renderer::init(SDL_Window *window) {
	context.window = window;
	context.device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, true, NULL);
	ENGINE_ASSERT(context.device);

	ENGINE_ASSERT(SDL_ClaimWindowForGPUDevice(context.device, context.window));

	depthTexture.format = getSupportedDepthFormat(context.device);
	ENGINE_ASSERT(depthTexture.format != SDL_GPU_TEXTUREFORMAT_INVALID);
}

void Renderer::render(Scene& scene) {
    ENGINE_ASSERT(scene.hashAnyComponent<PerspectiveCamera>() || scene.hashAnyComponent<OrthographicCamera>());
    bool hasPerspectiveCamera = scene.hashAnyComponent<PerspectiveCamera>();

	SDL_GPUCommandBuffer *commandBuffer = SDL_AcquireGPUCommandBuffer(context.device);

	GPUTexture swapchainTexture = {context};
	SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, context.window, &swapchainTexture.handle, &swapchainTexture.width, &swapchainTexture.height);
	if (!swapchainTexture.handle) {
		SDL_SubmitGPUCommandBuffer(commandBuffer);
		return;
	}

	SDL_GPUTextureFormat depthFormat = getSupportedDepthFormat(context.device);

	if (!depthTexture.handle || swapchainTexture.width != depthTextureWidth || swapchainTexture.height != depthTextureHeight) {
	    depthTexture.dispose();
		SDL_GPUTextureCreateInfo depthTextureInfo = {
		    .type = SDL_GPU_TEXTURETYPE_2D,
			.format = depthFormat,
			.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
			.width = swapchainTexture.width,
			.height = swapchainTexture.height,
			.layer_count_or_depth = 1,
			.num_levels = 1
		};
		depthTexture = std::move(GPUTexture(context, SDL_CreateGPUTexture(context.device, &depthTextureInfo),
			swapchainTexture.width, swapchainTexture.height, GPUTexture::getChannels(depthFormat)));

		ENGINE_ASSERT(depthTexture.handle);
	}

	if (swapchainTexture.width == 0 || swapchainTexture.height == 0) {
		SDL_SubmitGPUCommandBuffer(commandBuffer);
		return;
	}

	//clear color
	SDL_GPUDepthStencilTargetInfo depthStencilTargetInfo{};
	depthStencilTargetInfo.clear_depth = 1.0f;
	depthStencilTargetInfo.clear_stencil = 0.0f;
	depthStencilTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
	depthStencilTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
	depthStencilTargetInfo.stencil_load_op = SDL_GPU_LOADOP_CLEAR;
	depthStencilTargetInfo.stencil_store_op = SDL_GPU_STOREOP_STORE;
	depthStencilTargetInfo.cycle = true;
	depthStencilTargetInfo.texture = depthTexture.handle;

	SDL_GPUColorTargetInfo colorTargetInfo{};
	colorTargetInfo.clear_color = {
		settings.clearColor.r,
		settings.clearColor.g,
		settings.clearColor.b,
		settings.clearColor.a
	};
	colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
	colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
	colorTargetInfo.texture = swapchainTexture.handle;

	SDL_GPURenderPass* renderPass = SDL_BeginGPURenderPass(commandBuffer, &colorTargetInfo, 1, &depthStencilTargetInfo);
	if (!renderPass) {
		SDL_SubmitGPUCommandBuffer(commandBuffer);
		return;
	}

	Camera* camera = nullptr;

	if (hasPerspectiveCamera) {
		PerspectiveCamera& persCam = scene.getAnyComponent<PerspectiveCamera>();
		camera = &persCam;
	} else {
		OrthographicCamera& orthoCam = scene.getAnyComponent<OrthographicCamera>();
		camera = &orthoCam;
	}

	camera->updateAspect((float)swapchainTexture.width / (float)swapchainTexture.height);

	for (auto& entity : scene.getRegistry().view<Mesh>()) {
		Mesh& mesh = scene.getRegistry().get<Mesh>(entity);
		Transform& meshTransform = scene.getRegistry().get<Transform>(entity);
		meshTransform.updateMatrix();

		std::shared_ptr<Material> material = mesh.getMaterials()[0];
		std::shared_ptr<BufferGeometry> geometry = mesh.getGeometry();

		std::shared_ptr<Shader> vertexShader = material->getVertexShader();
		std::shared_ptr<Shader> fragmentShader = material->getFragmentShader();

		std::shared_ptr<RenderPipeline> pipeline = getPipeline(*geometry, vertexShader, fragmentShader, {
		    .depthFormat = depthFormat
		});
		SDL_BindGPUGraphicsPipeline(renderPass, pipeline->getHandle());

		//vertex buffers
		SDL_GPUBufferBinding bufferBindings[geometry->getAttributes().size()];
		for (auto& [name, attribute] : geometry->getAttributes()) {
			bufferBindings[attribute.location].buffer = geometry->getGPUBuffer(name).getHandle();
			bufferBindings[attribute.location].offset = 0;
		}
		SDL_BindGPUVertexBuffers(renderPass, 0, bufferBindings, geometry->getAttributes().size());

		//index buffer
		SDL_GPUBufferBinding indexBinding{};
		indexBinding.buffer = geometry->getIndexBuffer().getHandle();
		indexBinding.offset = 0;
		SDL_BindGPUIndexBuffer(renderPass, &indexBinding, SDL_GPU_INDEXELEMENTSIZE_32BIT);

		material->setBuiltinTransformData(meshTransform.matrix, camera->getViewMatrix(GLOBAL_UP), camera->getProjectionMatrix());

		material->uploadUniformData(commandBuffer);

		SDL_DrawGPUIndexedPrimitives(renderPass, mesh.getGeometry()->numIndices(), 1, 0, 0, 0);
	}

	SDL_EndGPURenderPass(renderPass);

	SDL_SubmitGPUCommandBuffer(commandBuffer);
}

void Renderer::dispose() {
	Shader::clearShaderCache();

	for (auto& entry : pipelineCache) {
		entry.second->dispose();
	}
	pipelineCache.clear();

	depthTexture.dispose();

	if (context.device) {
		SDL_DestroyGPUDevice(context.device);
		context.device = nullptr;
	}
}

std::shared_ptr<RenderPipeline> Renderer::getPipeline(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader, PipelineSettings settings) {
    uint32_t key = hashPipelineKey(geometry, vertexShader, fragmentShader);
    if (pipelineCache.contains(key)) return pipelineCache.at(key);

    std::shared_ptr<RenderPipeline> pipeline = std::make_shared<RenderPipeline>(context, geometry, vertexShader, fragmentShader, settings);
    pipelineCache.emplace(key, pipeline);
    return pipeline;
}

void Renderer::disposeAndRemovePipeline(BufferGeometry& geometry, std::shared_ptr<Shader> vertexShader, std::shared_ptr<Shader> fragmentShader) {
    uint32_t key = hashPipelineKey(geometry, vertexShader, fragmentShader);
    if (pipelineCache.contains(key)) {
        pipelineCache.at(key)->dispose();
        pipelineCache.erase(key);
    }
}
