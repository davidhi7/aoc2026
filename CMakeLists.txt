cmake_minimum_required(VERSION 3.20)
project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT MSVC)
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

file(GLOB days CONFIGURE_DEPENDS RELATIVE ${CMAKE_SOURCE_DIR} day*/main.cpp)
foreach(src ${days})
  get_filename_component(day ${src} DIRECTORY)
  add_executable(${day} ${src})
  target_include_directories(${day} PRIVATE ${CMAKE_SOURCE_DIR}/common)
endforeach()
