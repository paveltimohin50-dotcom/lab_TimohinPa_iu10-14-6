cmake_minimum_required(VERSION 3.16)
project(TimohinLabs LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

add_subdirectory(lab1)
add_subdirectory(lab2)
add_subdirectory(lab3)
add_subdirectory(lab4)
add_subdirectory(lab5)

find_package(QT NAMES Qt6 Qt5 QUIET COMPONENTS Core)
if(QT_FOUND)
    add_subdirectory(lab6)
else()
    message(STATUS "Qt Core not found. Skipping lab6.")
endif()

add_subdirectory(lab7)
add_subdirectory(lab8)
add_subdirectory(lab9)
add_subdirectory(lab10)
add_subdirectory(lab11)
