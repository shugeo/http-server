cmake_minimum_required(VERSION 3.20)

# set the project name
project(http-server)
find_package(yaml-cpp REQUIRED)
add_executable(http-server http_server.cpp main.cpp Socket.cpp
        Config.cpp
        Config.h
        IHttpRequest.cpp
        IHttpRequest.h)
target_include_directories(http-server PRIVATE .)

target_link_libraries(http-server yaml-cpp ssl crypto)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)