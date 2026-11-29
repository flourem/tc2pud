cmake_minimum_required(VERSION 3.23)
project(tc2pud)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED)
add_executable(program src/main.cpp)
target_link_libraries(program PRIVATE Boost::headers)
