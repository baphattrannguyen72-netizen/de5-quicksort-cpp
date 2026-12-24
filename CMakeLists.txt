cmake_minimum_required(VERSION 3.16)
project(De5QuickSort LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(de5_quicksort src/main.cpp)
target_include_directories(de5_quicksort PRIVATE src)

if(MSVC)
    target_compile_options(de5_quicksort PRIVATE /O2 /W4 /EHsc /utf-8)
else()
    target_compile_options(de5_quicksort PRIVATE -O2 -Wall -Wextra -Wpedantic)
endif()
