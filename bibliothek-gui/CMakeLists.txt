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

# GUI (wird nur gebaut, wenn Qt 6 installiert ist)
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
    add_executable(bibliothek_gui
        src/gui.cpp
        src/Person.cpp
        src/Date.cpp
        src/Medium.cpp
        src/Book.cpp
        src/Library.cpp
    )
    target_include_directories(bibliothek_gui PRIVATE include)
    target_compile_features(bibliothek_gui PRIVATE cxx_std_17)
    target_link_libraries(bibliothek_gui PRIVATE Qt6::Widgets)
endif()
