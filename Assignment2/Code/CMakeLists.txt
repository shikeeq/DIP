cmake_minimum_required(VERSION 3.10)
project(HW_2)

# Set the C++ standard to C++11
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the directory containing head.h
include_directories(${CMAKE_SOURCE_DIR})

# Add the executable
add_executable(a main.cpp function.cpp)

# Specify the path to the images directory
set(IMAGES_DIR ${CMAKE_SOURCE_DIR}/../images)

# Add a custom command to copy the image file to the build directory
add_custom_command(
    TARGET a POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    ${IMAGES_DIR}/Matterhorn.bmp
    ${CMAKE_BINARY_DIR}/Matterhorn.bmp
    COMMENT "Copying Matterhorn.bmp to build directory"
)