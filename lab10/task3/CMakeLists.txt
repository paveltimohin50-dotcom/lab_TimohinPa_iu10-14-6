cmake_minimum_required(VERSION 3.16)
project(lab10_task3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab10_task3 main.cpp)

if(MSVC)
    target_compile_options(lab10_task3 PRIVATE /utf-8)
endif()
