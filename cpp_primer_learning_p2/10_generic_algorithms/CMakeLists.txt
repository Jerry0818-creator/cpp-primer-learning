cmake_minimum_required(VERSION 3.28)
project(generic_algorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_executable(10_generic_algorithms 10_generic_algorithms.cpp)
target_compile_features(10_generic_algorithms PRIVATE cxx_std_26)