cmake_minimum_required(VERSION 3.16)
project(MyDrawingApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

file(GLOB_RECURSE SOURCES 
    "main.cpp"
    "Core/*.cpp"
    "IO/*.cpp"
    "Objects/*.cpp"
    "Tools/*.cpp"
    "UI/*.cpp"
)

file(GLOB_RECURSE HEADERS 
    "Core/*.hpp"
    "IO/*.hpp"
    "Objects/*.hpp"
    "Tools/*.hpp"
    "UI/*.hpp"
)

add_executable(MyDrawingApp ${SOURCES} ${HEADERS})
target_link_libraries(MyDrawingApp PRIVATE Qt6::Widgets)
target_include_directories(MyDrawingApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})