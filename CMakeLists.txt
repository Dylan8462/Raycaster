cmake_minimum_required(VERSION 3.16)
project(Raycaster LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
set(GLFW_BUILD_DOCS OFF) set(GLFW_BUILD_TESTS OFF) set(GLFW_BUILD_EXAMPLES OFF)
FetchContent_MakeAvailable(glfw)

add_executable(raycaster src/main.cpp glad/src/gl.c)
target_include_directories(raycaster PRIVATE glad/include)
target_link_libraries(raycaster PRIVATE glfw)
