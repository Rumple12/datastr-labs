cmake_minimum_required(VERSION 3.24)
project(datastrukturlabb1)

set(CMAKE_CXX_STANDARD 17)

add_executable(datastrukturlabb1 main.cpp reader.h reader.cpp matrix.h matrix.cpp dijkstra.cpp dijkstra.h export)
