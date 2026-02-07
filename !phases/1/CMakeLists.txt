cmake_minimum_required(VERSION 3.10)
project(virtual_drive_phase1)

set(CMAKE_CXX_STANDARD 17)

add_library(virtual_drive_phase1 STATIC virtual_drive.cpp)
add_executable(virtual_drive_phase1_main main.cpp)
target_link_libraries(virtual_drive_phase1_main virtual_drive_phase1)