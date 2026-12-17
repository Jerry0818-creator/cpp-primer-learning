cmake_minimum_required(VERSION 3.28)
project(sequential_containers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(02_containers 02_containers.cpp)
target_compile_features(02_containers PRIVATE cxx_std_26)