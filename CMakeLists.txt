cmake_minimum_required(VERSION 3.10)
project(Bibliothek CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bibliothek
    src/main.cpp
    src/Person.cpp
    src/Date.cpp
    src/Medium.cpp
    src/Book.cpp
    src/Library.cpp
)
target_include_directories(bibliothek PRIVATE include)
