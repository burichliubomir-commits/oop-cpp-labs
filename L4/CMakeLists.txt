cmake_minimum_required(VERSION 3.10)
project(L4 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(L4
        main.cpp
        SportGame.h
        SportGame.cpp
        Football.h
        Football.cpp
)

target_compile_definitions(L4 PRIVATE L4_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")