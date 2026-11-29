cmake_minimum_required(VERSION 3.10)
project(L5 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(L5
        main.cpp
        Employee.h
        Employee.cpp
        HourlyEmployee.h
        HourlyEmployee.cpp
        SalariedEmployee.h
        SalariedEmployee.cpp
)