cmake_minimum_required(VERSION 3.31)
project("project-planet")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory("vendor")

file(GLOB_RECURSE src CONFIGURE_DEPENDS "src/*.cpp" "src/*.hpp")

add_executable(project-planet-client ${src})

set(SPIRV_REFLECT_STATIC_LIB ON CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_EXECUTABLE OFF CACHE BOOL "" FORCE)

target_include_directories(
    project-planet-client
    PRIVATE
    "vendor/sdl3/include"
    "vendor/glm/glm"
    "vendor/spirv-reflect"
    "vendor/spdlog/include/spdlog"
    "vendor/stduuid/include"
    )
target_link_libraries(
    project-planet-client
    PRIVATE
    SDL3::SDL3
    spirv-reflect-static
    spdlog::spdlog
    stduuid
    EnTT::EnTT
    )

#COPY FRESH ASSETS FOLDER TO BUILD DIR

file(COPY "assets" DESTINATION "${CMAKE_BINARY_DIR}")

#COPY SDL3 BINARIES TO BUILD DIR
if(WIN32)
add_custom_command(TARGET project-planet-client POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different
				$<TARGET_FILE:SDL3::SDL3>
				$<TARGET_FILE_DIR:project-planet-client>
				)
endif()
