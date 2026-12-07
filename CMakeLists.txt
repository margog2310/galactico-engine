cmake_minimum_required(VERSION 3.20)

project(Galactico)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_FLAGS_DEBUG "-g -Wall -Wextra -Werror")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fsanitize=address")

include(FetchContent)
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
)
FetchContent_MakeAvailable(glfw)
add_library(glad 
    external/glad/src/gl.c
)
target_include_directories(glad
    PUBLIC
    external/glad/include
)

add_executable(Galactico
    source/main.cpp
    source/core/init.cpp
    source/graphics/render.cpp
    source/graphics/camera.cpp
    source/graphics/input.cpp
    source/graphics/textures/stb_image.cpp
    source/graphics/textures/texture.cpp
    shaders/shader.cpp)
target_include_directories(Galactico
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include)
target_include_directories(Galactico
    PRIVATE
    ${PROJECT_SOURCE_DIR}/external/glm)
target_link_libraries(Galactico
    PRIVATE
    glfw
    glad
)
if(WIN32)
    target_link_libraries(Galactico PRIVATE opengl32)
endif()