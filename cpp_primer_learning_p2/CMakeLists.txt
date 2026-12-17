cmake_minimum_required(VERSION 3.28)
project(cpp_primer_learning_p2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/09_sequential_containers/CMakeLists.txt")
    add_subdirectory(09_sequential_containers)
endif()