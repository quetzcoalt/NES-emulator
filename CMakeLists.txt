cmake_minimum_required(VERSION 3.5.0)
project(nesemul VERSION 0.1.0 LANGUAGES C CXX)

add_executable(nesemul main.cpp)

include(CTest)
enable_testing()