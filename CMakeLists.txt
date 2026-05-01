cmake_minimum_required(VERSION 4.1)
project(OPTICOURIER)

set(CMAKE_CXX_STANDARD 20)

add_executable(OPTICOURIER main.cpp
        graph.h
        graph.cpp
        bellman_ford.h
        bellman_ford.cpp
        truck.h
        truck.cpp
        router.h
        router.cpp
        output.h
        output.cpp
)
