cmake_minimum_required(VERSION 3.12)
project(WyznaczaniePierwiastkowWielomianu)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Projekt "main.cpp" "test.cpp" "sturm.h" "sturm.cpp" "test.h" "bisekcja.cpp" "bisekcja.h")
