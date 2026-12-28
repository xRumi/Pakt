include(FetchContent)

# Get GoogleTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
    SYSTEM
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Build Server
add_executable(unit_tests
    tests.cpp
    Packet_test.cpp
    ChainBuffer_test.cpp
)

target_include_directories(unit_tests PRIVATE ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/server ${CMAKE_SOURCE_DIR}/client)

target_link_libraries(unit_tests
    PRIVATE GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)