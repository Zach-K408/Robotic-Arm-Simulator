cmake_minimum_required(VERSION 3.10)
project(robotic_arm_simulator_ LANGUAGES CXX) 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories("C:/msys64/mingw64/include")

link_directories("C:/msys64/mingw64/lib")

add_executable(main
    src/main.cpp
    src/inverse_kinematics.cpp
    src/model.cpp
)

add_executable(test
    src/unit_test.cpp
    src/inverse_kinematics.cpp
    src/model.cpp
)

# --------------------------------- Linux -------------------------------------

find_package(GTest REQUIRED)

target_include_directories(main PRIVATE)

target_link_libraries(main PRIVATE
GTest::gtest
GTest::gtest_main
pthread
)

target_link_libraries(test PRIVATE
    GTest::gtest
    GTest::gtest_main
    pthread
)