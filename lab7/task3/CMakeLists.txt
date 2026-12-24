cmake_minimum_required(VERSION 3.16)
project(lab7_task3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab7_task3 main.cpp)

if(MSVC)
    target_compile_options(lab7_task3 PRIVATE /utf-8)
endif()

configure_file(lab7f_in.txt "${CMAKE_BINARY_DIR}/lab7f_in.txt" COPYONLY)
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
    configure_file(lab7f_in.txt "${CMAKE_BINARY_DIR}/${config}/lab7f_in.txt" COPYONLY)
endforeach()
