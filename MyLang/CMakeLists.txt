cmake_minimum_required(VERSION 3.22)

project(MyLang)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(lexer)

add_executable(MyLang main.cpp)
target_link_libraries(MyLang PRIVATE lexer)
target_include_directories(MyLang PRIVATE lexer)