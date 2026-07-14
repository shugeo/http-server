cmake_minimum_required(VERSION 3.20)

# set the project name
project(http-server)

add_executable(http-server http_server.cpp main.cpp Socket.cpp )
target_include_directories(http-server PRIVATE .)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)