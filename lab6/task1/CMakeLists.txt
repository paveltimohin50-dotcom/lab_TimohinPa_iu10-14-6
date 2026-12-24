cmake_minimum_required(VERSION 3.16)
project(lab6_task1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_executable(lab6_task1 main.cpp)
target_link_libraries(lab6_task1 PRIVATE Qt${QT_VERSION_MAJOR}::Core)

if(MSVC)
    target_compile_options(lab6_task1 PRIVATE /utf-8)
endif()

configure_file(lab1f_in.txt "${CMAKE_BINARY_DIR}/lab1f_in.txt" COPYONLY)
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
    configure_file(lab1f_in.txt "${CMAKE_BINARY_DIR}/${config}/lab1f_in.txt" COPYONLY)
endforeach()
