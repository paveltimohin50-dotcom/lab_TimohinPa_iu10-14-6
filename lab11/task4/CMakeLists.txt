cmake_minimum_required(VERSION 3.16)
project(lab11_task4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab11_task4 main.cpp)

if(MSVC)
    target_compile_options(lab11_task4 PRIVATE /utf-8)
endif()
