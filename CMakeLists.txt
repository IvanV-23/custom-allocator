cmake_minimum_required(VERSION 3.10)
project(CustomMemoryAllocator VERSION 1.0)

# Set C++20 standard (the modern way)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the 'include' directory for headers
include_directories(include)

# Create the executable
add_executable(MemoryProject src/main.cpp src/Allocator.cpp)
