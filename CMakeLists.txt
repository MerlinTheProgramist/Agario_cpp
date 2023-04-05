cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)

project(Agario_cpp)

find_package(raylib 3.0 REQUIRED)
include_directories(${RAYLIB_INCLUDE_DIR})

file(GLOB SRCS src/main.cpp src/blob.cpp src/*.h)
add_executable(agario ${SRCS})
target_link_libraries(agario raylib)