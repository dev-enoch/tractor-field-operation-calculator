cmake_minimum_required(VERSION 3.10)
project(TractorFieldOperationCalculator VERSION 3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

include_directories(include)

add_executable(tractor_calculator
    src/main.cpp
    src/CLI.cpp
    src/Calculator.cpp
    src/Storage.cpp
    src/Implement.cpp
    src/Field.cpp
)
