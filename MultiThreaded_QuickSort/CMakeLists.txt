cmake_minimum_required(VERSION 4.0)
project(SO_Projekt)

set(CMAKE_CXX_STANDARD 20)

add_executable(SO_Projekt main.cpp
        MultiThreadedQuickSort.cpp
        MultiThreadedQuickSort.h
        RandomArray.cpp
        RandomArray.h
)
