cmake_minimum_required(VERSION 3.10)
project(robotic_arm_simulator_ LANGUAGES CXX) 

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(
    ${CMAKE_SOURCE_DIR}/imgui
    ${CMAKE_SOURCE_DIR}/src
    ${GTEST_INCLUDE_DIRS}
    "C:/msys64/mingw64/include"
)

link_directories("C:/msys64/mingw64/lib")

# User Interface
add_executable(app
    app.cpp
    src/user_input.cpp
    src/model.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_glfw.cpp
    imgui/backends/imgui_impl_opengl3.cpp
)

# Inverse Kinematics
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

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GTest REQUIRED)

# User Interface
target_include_directories(app PRIVATE
usr/include/GLFW
)

target_link_libraries(app PRIVATE
glfw
OpenGL::GL
GTest::gtest 
GTest::gtest_main
pthread
)

# Inverse Kinematics
target_include_directories(main PRIVATE)

target_link_libraries(main PRIVATE
GTest::gtest
GTest::gtest_main
pthread
)



