cmake_minimum_required(VERSION 3.16)
project(lab6_task2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)

add_executable(lab6_task2 main.cpp)
target_link_libraries(lab6_task2 PRIVATE Qt${QT_VERSION_MAJOR}::Core)

if(MSVC)
    target_compile_options(lab6_task2 PRIVATE /utf-8)
endif()

configure_file(lab4f_in.txt "${CMAKE_BINARY_DIR}/lab4f_in.txt" COPYONLY)
foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
    configure_file(lab4f_in.txt "${CMAKE_BINARY_DIR}/${config}/lab4f_in.txt" COPYONLY)
endforeach()
