cmake_minimum_required(VERSION 3.14)
project(VehicleMonitoringTests CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
# Prevent GoogleTest from overriding our compiler/linker options when building with Visual Studio
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(CTest)
enable_testing()

add_executable(vehicle_tests
  test_vehicle.cpp
  ../Vehicle.cpp
  ../FleetManager.cpp
)
target_include_directories(vehicle_tests PRIVATE ${CMAKE_CURRENT_LIST_DIR}/..)
target_link_libraries(vehicle_tests PRIVATE GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(vehicle_tests DISCOVERY_MODE PRE_TEST)

# Also register a direct CTest entry to ensure tests are discovered on all generators
# and when discovery is disabled.
add_test(NAME vehicle_tests_all COMMAND $<TARGET_FILE:vehicle_tests> --gtest_color=yes)


