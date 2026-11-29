cmake_minimum_required(VERSION 3.21)

# Use vcpkg in manifest mode (installs packages from vcpkg.json at configure time)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# emit compile_commands.json (only honored by Ninja / Makefile generators)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(GLEW REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

# SLD.Core submodule (provides SLD::Core and the sld.hpp include path), linked statically
set(SLD_CORE_STATIC ON CACHE BOOL "" FORCE)
add_subdirectory(SLD.Core)

add_executable(aoc2026 WIN32 src/aoc2026.cpp)
target_include_directories(aoc2026 PRIVATE include)
target_compile_definitions(aoc2026 PRIVATE UNICODE _UNICODE)
target_link_libraries(aoc2026 PRIVATE SLD::Core GLEW::GLEW imgui::imgui OpenGL::GL)
