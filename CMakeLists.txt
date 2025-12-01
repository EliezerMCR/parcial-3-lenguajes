cmake_minimum_required(VERSION 3.14)
project(TypeManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/DataType.cpp
    src/AtomicType.cpp
    src/StructType.cpp
    src/UnionType.cpp
    src/MemoryCalculator.cpp
    src/TypeManager.cpp
    src/CommandParser.cpp
)

# Library
add_library(type_manager_lib ${SOURCES})
target_include_directories(type_manager_lib PUBLIC include)

# Main executable
add_executable(type_manager src/main.cpp)
target_link_libraries(type_manager type_manager_lib)

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# Tests
enable_testing()
add_executable(test_type_manager
    tests/AtomicTypeTest.cpp
    tests/StructTypeTest.cpp
    tests/UnionTypeTest.cpp
    tests/TypeManagerTest.cpp
    tests/MemoryCalculatorTest.cpp
)
target_link_libraries(test_type_manager type_manager_lib gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(test_type_manager)