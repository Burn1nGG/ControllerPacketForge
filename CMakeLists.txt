cmake_minimum_required(VERSION 3.10)
project(CplusPacketSend)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(CplusPacketSend src/main.cpp)

# Include directories
target_include_directories(CplusPacketSend PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
