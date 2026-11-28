cmake_minimum_required (VERSION 3.8)

project(NinoEngine LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_CURRENT_SOURCE_DIR}/CMake"
)

include(NinoModule)

add_subdirectory(ThirdParty)
add_subdirectory(Engine)
add_subdirectory(Editor)