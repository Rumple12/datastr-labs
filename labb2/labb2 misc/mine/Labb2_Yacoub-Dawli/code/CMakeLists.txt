cmake_minimum_required(VERSION 3.24)
project(COOL_SORTS)

set(CMAKE_CXX_STANDARD 17)

add_executable(CoolSorts
        main.cpp

        # sorting algorithms
        algo_sorts.h
        algo_sorts.cpp

        # data generators
        data_factory.h
        data_factory.cpp

        # performance measurement
        perf_report.h
        perf_report.cpp
)
