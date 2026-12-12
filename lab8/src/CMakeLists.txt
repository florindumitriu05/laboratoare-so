cmake_minimum_required(VERSION 4.4)
project(src)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

add_executable(src main.cpp
        Car.cpp
        BridgeMonitor.cpp
        util/TimeService.cpp
        util/ThreadHelper.cpp)
