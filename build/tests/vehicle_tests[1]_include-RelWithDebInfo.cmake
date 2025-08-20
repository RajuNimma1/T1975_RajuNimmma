if(EXISTS "C:/Users/Raju/Desktop/Vehicle/build/tests/RelWithDebInfo/vehicle_tests.exe")
  if(NOT EXISTS "C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_tests-RelWithDebInfo.cmake" OR
     NOT "C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_tests-RelWithDebInfo.cmake" IS_NEWER_THAN "C:/Users/Raju/Desktop/Vehicle/build/tests/RelWithDebInfo/vehicle_tests.exe" OR
     NOT "C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_tests-RelWithDebInfo.cmake" IS_NEWER_THAN "${CMAKE_CURRENT_LIST_FILE}")
    include("C:/Program Files/CMake/share/cmake-4.1/Modules/GoogleTestAddTests.cmake")
    gtest_discover_tests_impl(
      TEST_EXECUTABLE [==[C:/Users/Raju/Desktop/Vehicle/build/tests/RelWithDebInfo/vehicle_tests.exe]==]
      TEST_EXECUTOR [==[]==]
      TEST_WORKING_DIR [==[C:/Users/Raju/Desktop/Vehicle/build/tests]==]
      TEST_EXTRA_ARGS [==[]==]
      TEST_PROPERTIES [==[]==]
      TEST_PREFIX [==[]==]
      TEST_SUFFIX [==[]==]
      TEST_FILTER [==[]==]
      NO_PRETTY_TYPES [==[FALSE]==]
      NO_PRETTY_VALUES [==[FALSE]==]
      TEST_LIST [==[vehicle_tests_TESTS]==]
      CTEST_FILE [==[C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_tests-RelWithDebInfo.cmake]==]
      TEST_DISCOVERY_TIMEOUT [==[5]==]
      TEST_DISCOVERY_EXTRA_ARGS [==[]==]
      TEST_XML_OUTPUT_DIR [==[]==]
    )
  endif()
  include("C:/Users/Raju/Desktop/Vehicle/build/tests/vehicle_tests[1]_tests-RelWithDebInfo.cmake")
else()
  add_test(vehicle_tests_NOT_BUILT vehicle_tests_NOT_BUILT)
endif()
