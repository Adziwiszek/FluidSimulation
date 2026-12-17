include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
)
FetchContent_MakeAvailable(googletest)

set(TEST_NAME MathTests)
add_executable(${TEST_NAME} jacobi_test.cpp)
target_link_libraries(${TEST_NAME} PRIVATE Solver GTest::gmock_main)

include(GoogleTest)
gtest_discover_tests(${TEST_NAME})
