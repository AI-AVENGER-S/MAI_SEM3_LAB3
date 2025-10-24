cmake_minimum_required(VERSION 3.10)
project(MAI_SEM3_LAB3)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

set(COMMON_SOURCES 
    src/point.cpp
    src/figure.cpp
    src/rectangle.cpp 
    src/square.cpp 
    src/trapezoid.cpp
    src/array.cpp
)

add_executable(lab3 main.cpp ${COMMON_SOURCES})
target_include_directories(lab3 PUBLIC include)

add_executable(tests tests/tests01.cpp ${COMMON_SOURCES})
target_include_directories(tests PUBLIC include)
target_link_libraries(tests GTest::gtest_main Threads::Threads)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

enable_testing()
add_test(NAME UnitTests COMMAND tests)