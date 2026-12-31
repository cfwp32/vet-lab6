cmake_minimum_required(VERSION 3.20)
project(vet_server CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vet_server
    src/main.cpp
    src/animal.cpp
)

target_include_directories(vet_server PRIVATE include)