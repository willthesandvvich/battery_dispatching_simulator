cmake_minimum_required(VERSION 3.16)

project(battery_dispatch_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(battery_dispatch_sim
    source/main.cpp
    source/battery.cpp
)

target_include_directories(battery_dispatch_sim
    PRIVATE
        include
)