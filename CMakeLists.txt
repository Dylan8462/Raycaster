cmake_minimum_required(VERSION 3.16)
project(Raycaster LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(glfw3 REQUIRED)

add_executable(raycaster src/main.cpp glad/src/gl.c)
target_include_directories(raycaster PRIVATE glad/include)
target_link_libraries(raycaster PRIVATE glfw)
