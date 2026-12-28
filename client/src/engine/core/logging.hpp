#pragma once

#include <spdlog.h>
#include <iostream>
#include <cpptrace/cpptrace.hpp>

#define INIT_LOGGING() spdlog::set_level(spdlog::level::debug);

#define ENGINE_LOG_DEBUG(msg, ...) spdlog::debug(msg, __VA_ARGS__)
#define ENGINE_LOG_INFO(msg, ...) spdlog::info(msg, __VA_ARGS__)
#define ENGINE_LOG_WARN(msg, ...) spdlog::warn(msg, __VA_ARGS__)
#define ENGINE_LOG_ERROR(msg, ...) spdlog::error(msg, __VA_ARGS__)

#define ENGINE_FATAL(msg, ...) \
	cpptrace::generate_trace(1).print(); \
	spdlog::critical(msg, __VA_ARGS__); \
	throw std::runtime_error("Fatal error: " msg); \

#define ENGINE_ASSERT(condition) if (!(condition)) { \
	cpptrace::generate_trace(1).print(); \
	ENGINE_LOG_ERROR("Assertion failed at file {} line {}: {}", __FILE__, __LINE__, #condition); \
	throw std::runtime_error("Assertion failed: " #condition); \
}
