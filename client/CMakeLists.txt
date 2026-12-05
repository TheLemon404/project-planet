cmake_minimum_required(VERSION 3.31)
project("project-planet")

add_subdirectory("vendor")

file(GLOB_RECURSE src CONFIGURE_DEPENDS "src/*.cpp" "src/*.hpp")

add_executable(project-planet-client ${src})
