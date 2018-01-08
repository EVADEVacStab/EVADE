cmake_minimum_required(VERSION 3.1)
project(EVADE)
include(CTest)
set(CMAKE_CXX_STANDARD 11)

include_directories (${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(src)

add_subdirectory(tests)
