cmake_minimum_required(VERSION 3.10)
project(virtual_drive_phase3 VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_library(drive_sim SHARED
  src/virtual_drive.cpp
  src/drive_api.cpp
)

target_include_directories(drive_sim PRIVATE src)

if(WIN32)
  set_target_properties(drive_sim PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
  )
endif()
  