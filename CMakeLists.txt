cmake_minimum_required(VERSION 3.20)
project(TONGUE_Input)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Core paths ----
set(TONGUE_CORE_DIR "${CMAKE_SOURCE_DIR}/../TONGUE-Core")

# ---- Input library ----
add_library(TONGUE-Input STATIC
    src/InputManager.cpp
)

target_include_directories(TONGUE-Input PUBLIC
    include
    ${TONGUE_CORE_DIR}/include
)

# Link Core safely if it exists
if(EXISTS "${TONGUE_CORE_DIR}/build/Debug/TONGUE-Core.lib")
    target_link_libraries(TONGUE-Input PUBLIC
        "${TONGUE_CORE_DIR}/build/Debug/TONGUE-Core.lib"
    )
endif()

# ---- Tests ----
enable_testing()

find_package(GTest CONFIG REQUIRED)

add_executable(InputManagerTests
    tests/InputManagerTests.cpp
)

target_link_libraries(InputManagerTests
    PRIVATE
    TONGUE-Input
    GTest::gtest
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(InputManagerTests)
