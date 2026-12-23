cmake_minimum_required(VERSION 3.16)
project(Raycaster LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(SDL REQUIRED)   # this is SDL 1.2

add_executable(raycaster src/main.cpp src/quickcg.cpp)
target_include_directories(raycaster PRIVATE ${SDL_INCLUDE_DIR})
target_link_libraries(raycaster PRIVATE ${SDL_LIBRARY})
