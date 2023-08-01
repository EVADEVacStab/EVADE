cmake_minimum_required(VERSION 3.10)
project(Evade)

find_package(pybind11 REQUIRED)

pybind11_add_module(${PROJECT_NAME} binding.cpp)

target_compile_definitions(${PROJECT_NAME} PRIVATE VERSION_INFO=${EXAMPLE_VERSION_INFO})
