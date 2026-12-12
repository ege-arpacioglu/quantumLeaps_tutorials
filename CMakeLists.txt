cmake_minimum_required(VERSION 3.25)

project(quantumleaps_tutorials LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)   # gnu11: the startup code uses GNU extensions

include(cmake/nucleo-c031c6.cmake)

# One folder per course lesson.
add_subdirectory(lesson5)
add_subdirectory(lesson6)
