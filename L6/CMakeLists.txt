cmake_minimum_required(VERSION 3.10)
project(L6 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(L6_Task1
        Task1/main.cpp
        Task1/ArrayUtils.h
)

add_executable(L6_Task2
        Task2/main.cpp
        Task2/FileHandler.h
)