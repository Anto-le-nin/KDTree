cmake_minimum_required(VERSION 3.16)
project(kdtree)

add_library(kdtree INTERFACE)
add_library(kdtree::kdtree ALIAS kdtree)

target_include_directories(kdtree INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/kdtree/include>)


add_executable(example_1 examples/example_1.cpp)
target_link_libraries(example_1 PRIVATE kdtree::kdtree)

add_executable(example_2 examples/example_2.cpp)
target_link_libraries(example_2 PRIVATE kdtree::kdtree)

add_executable(example_3 examples/example_3.cpp)
target_link_libraries(example_3 PRIVATE kdtree::kdtree)