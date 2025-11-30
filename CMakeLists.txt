# CMakeLists.txt for Huffman Showcase GTKmm Project

cmake_minimum_required(VERSION 3.16)

project(HuffmanShowcase LANGUAGES CXX C)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED gtkmm-4.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_library(huffman_engine STATIC huffman.c)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        huffman_engine
        ${GTKMM_LIBRARIES}
        m
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        ${GTKMM_INCLUDE_DIRS}
        .
)

target_compile_options(${PROJECT_NAME}
    PRIVATE
        ${GTKMM_CFLAGS_OTHER}
)