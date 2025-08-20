cmake_minimum_required(VERSION 3.12)
#
# @file CMakeLists.txt
# @brief Build configuration for the Vehicle Monitoring console app.
#
project(VehicleMonitoring CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable CTest at the top level so subdirectory tests register properly
include(CTest)
enable_testing()

add_executable(vehicle_monitor
    main.cpp
    Vehicle.cpp
    FleetManager.cpp
    VehicleSimulator.h
)

target_include_directories(vehicle_monitor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Tests
add_subdirectory(tests)


