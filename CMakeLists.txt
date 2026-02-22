cmake_minimum_required(VERSION 3.20)

project(Task2_Prykhodko LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Task2_Prykhodko
        main.cpp
        rle.cpp
)

if (MSVC)
    target_compile_options(Task2_Prykhodko PRIVATE
            /W4
            /permissive-
    )
else()
    target_compile_options(Task2_Prykhodko PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
    )
endif()
