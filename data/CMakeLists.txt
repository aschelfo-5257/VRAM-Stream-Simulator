cmake_minimum_required(VERSION 3.10)
project(VRAMStreamSimulator)
set(CMAKE_CXX_STANDARD 17)
add_executable(output.s main.cpp VRAMCache.cpp)
