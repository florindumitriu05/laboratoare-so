cmake_minimum_required(VERSION 4.3)
project(src)

set(CMAKE_CXX_STANDARD 20)

add_executable(src main.cpp
        Car.cpp
        BridgeMonitor.cpp
        util/TimeService.cpp
        util/ThreadHelper.cpp)
