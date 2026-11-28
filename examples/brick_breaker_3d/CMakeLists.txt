cmake_minimum_required(VERSION 3.16)

project(OchengineBrickBreaker3D LANGUAGES CXX)

if(NOT TARGET ochengine::ochengine)
    add_subdirectory(../.. "${CMAKE_CURRENT_BINARY_DIR}/ochengine")
endif()

add_executable(brick_breaker_3d brick_breaker_3d.cpp)

target_link_libraries(brick_breaker_3d PRIVATE ochengine::ochengine)
