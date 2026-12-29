cmake_minimum_required(VERSION 3.31)
project("project-planet")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#spirv-reflect settings
set(SPIRV_REFLECT_STATIC_LIB ON CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_EXECUTABLE OFF CACHE BOOL "" FORCE)

#manifold settings
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(MANIFOLD_TEST OFF CACHE BOOL "" FORCE)
set(MANIFOLD_PYBIND OFF CACHE BOOL "" FORCE)
set(MANIFOLD_JSBIND OFF CACHE BOOL "" FORCE)
set(MANIFOLD_PAR OFF CACHE BOOL "" FORCE) # Set to ON if you want TBB multithreading

#compile shaders
file(GLOB SLANG_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/*.slang")
set(SPV_OUTPUTS "")

foreach(SLANG_FILE ${SLANG_SOURCES})
  get_filename_component(SHADER_NAME ${SLANG_FILE} NAME_WE)
  set(VERT_SPV "${CMAKE_CURRENT_BINARY_DIR}/assets/shaders/${SHADER_NAME}.vert.spv")
  set(FRAG_SPV "${CMAKE_CURRENT_BINARY_DIR}/assets/shaders/${SHADER_NAME}.frag.spv")

  add_custom_command(
    OUTPUT ${VERT_SPV} ${FRAG_SPV}
    COMMAND
    ${CMAKE_COMMAND}
    -E make_directory
    "${CMAKE_CURRENT_BINARY_DIR}/assets/shaders"
    COMMAND
    slangc
    -I "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/modules"
    ${SLANG_FILE}
    -target spirv
    -profile spirv_1_0
    -matrix-layout-column-major
    -fvk-use-entrypoint-name
    -entry vertexMain
    -stage vertex
    -o ${VERT_SPV}
    COMMAND
    slangc
    -I "${CMAKE_CURRENT_SOURCE_DIR}/assets/shaders/modules"
    ${SLANG_FILE}
    -target spirv
    -profile spirv_1_0
    -matrix-layout-column-major
    -fvk-use-entrypoint-name
    -entry fragmentMain
    -stage fragment
    -o ${FRAG_SPV}
    DEPENDS ${SLANG_FILE}
    COMMENT "Compiling ${SHADER_NAME}.slang to SPIR-V"
  )
  list(APPEND SPV_OUTPUTS ${VERT_SPV} ${FRAG_SPV})
endforeach()

add_custom_target(Shaders ALL DEPENDS ${SPV_OUTPUTS})

add_subdirectory("vendor")

file(GLOB_RECURSE src CONFIGURE_DEPENDS "src/*.cpp" "src/*.hpp")

add_executable(project-planet-client ${src})
add_dependencies(project-planet-client Shaders)

target_compile_definitions(project-planet-client PRIVATE
    GLM_FORCE_DEPTH_ZERO_TO_ONE
    GLM_FORCE_LEFT_HANDED # Use if +Z is forward with +X right and +Y up
)

target_include_directories(
    project-planet-client
    PRIVATE
    "vendor/sdl3/include"
    "vendor/glm/glm"
    "vendor/spirv-reflect"
    "vendor/spdlog/include/spdlog"
    "vendor/stduuid/include"
    "vendor/cpptrace/include"
    "vendor/manifold/include"
    )
target_link_libraries(
    project-planet-client
    PRIVATE
    SDL3::SDL3
    spirv-reflect-static
    spdlog::spdlog
    stduuid
    EnTT::EnTT
    cpptrace::cpptrace
    manifold::manifold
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
