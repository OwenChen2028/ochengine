cmake_minimum_required(VERSION 3.16)

project(OchengineBrickBreaker LANGUAGES CXX)

if(NOT TARGET ochengine::ochengine)
    add_subdirectory(../.. "${CMAKE_CURRENT_BINARY_DIR}/ochengine")
endif()

add_executable(brick_breaker brick_breaker.cpp)

target_link_libraries(brick_breaker PRIVATE ochengine::ochengine)
