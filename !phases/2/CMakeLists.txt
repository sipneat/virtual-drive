cmake_minimum_required(VERSION 3.10)
project(virtual_drive_phase2)

set(CMAKE_CXX_STANDARD 17)

add_library(virtual_drive_phase2 STATIC virtual_drive.cpp)
add_executable(virtual_drive_phase2_main main.cpp)
target_link_libraries(virtual_drive_phase2_main virtual_drive_phase2)