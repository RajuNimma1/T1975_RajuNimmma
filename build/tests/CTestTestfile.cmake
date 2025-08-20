# CMake generated Testfile for 
# Source directory: C:/Users/Raju/Desktop/Vehicle/Vehicle/tests
# Build directory: C:/Users/Raju/Desktop/Vehicle/build/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
include("C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_include.cmake")
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(vehicle_tests_all "C:/Users/Raju/Desktop/Vehicle/build/tests/Debug/vehicle_tests.exe" "--gtest_color=yes")
  set_tests_properties(vehicle_tests_all PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;33;add_test;C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(vehicle_tests_all "C:/Users/Raju/Desktop/Vehicle/build/tests/Release/vehicle_tests.exe" "--gtest_color=yes")
  set_tests_properties(vehicle_tests_all PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;33;add_test;C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(vehicle_tests_all "C:/Users/Raju/Desktop/Vehicle/build/tests/MinSizeRel/vehicle_tests.exe" "--gtest_color=yes")
  set_tests_properties(vehicle_tests_all PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;33;add_test;C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(vehicle_tests_all "C:/Users/Raju/Desktop/Vehicle/build/tests/RelWithDebInfo/vehicle_tests.exe" "--gtest_color=yes")
  set_tests_properties(vehicle_tests_all PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;33;add_test;C:/Users/Raju/Desktop/Vehicle/Vehicle/tests/CMakeLists.txt;0;")
else()
  add_test(vehicle_tests_all NOT_AVAILABLE)
endif()
subdirs("../_deps/googletest-build")
