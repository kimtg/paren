# The Paren Programming Language

cmake_minimum_required(VERSION 2.8)

if(CMAKE_COMPILER_IS_GNUCXX)
  add_definitions(-std=c++0x)
endif()

if(MSVC)
  add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

add_library(libparen libparen.cpp)
add_executable(paren paren.cpp)
target_link_libraries(paren libparen)
