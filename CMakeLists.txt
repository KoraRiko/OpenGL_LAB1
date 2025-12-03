cmake_minimum_required(VERSION 3.10)
project(hello_opengl VERSION 1.0.0)

find_package(OpenGL REQUIRED)

add_executable(hello_opengl 
    src/config.h 
    src/main.cpp 
    src/house.h
    src/house.cpp
    src/steve.h
    src/steve.cpp
    src/glad.c
)

# Add include directories for GLFW headers
target_include_directories(hello_opengl PRIVATE dependencies)

target_link_libraries(hello_opengl glfw3 OpenGL::GL)