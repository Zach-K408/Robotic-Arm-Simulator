cmake_minimum_required(VERSION 3.10)
project(RoboticArmSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------- INCLUDE DIRECTORIES -------------
include_directories(
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/include/imgui
    ${GTEST_INCLUDE_DIRS}
)

# ---------------------- FIND PACKAGES -------------------
# Perfer newer OpenGL when available.
cmake_policy(SET CMP0072 NEW)

# Tell CMake where to find glfw
#set(GLFW3_DIR "/usr/lib/x86_64-linux-gnu/cmake/glfw3")
#set(GLFW_LIB "/usr/lib/x86_64-linux-gnu/libglfw.so")
#set(GLFW_INCLUDE "/usr/include")

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GTest)

# DEFINE SHARED LOGIC
#file(GLOB CORE_SOURCES
#    "src/Math/*.cpp" 
#    "src/Graphics/*.cpp"
#    "src/Model.cpp"
#    "src/glad.c"
#)

# ---------------------- ADD EXECUTABLES -----------------
# EXECUTABLE 1: Main Routine
add_executable(Main
    Main.cpp
    src/GUI.cpp
    src/UserInput.cpp
    src/Model.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/backends/imgui_impl_glfw.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/backends/imgui_impl_opengl3.cpp
)

# EXECUTABLE 2: Simulation App
#add_executable(IK_TrajGen_Sim_Test 
#    src/IK_TrajGen_Sim_Test.cpp         # The specific entry point
#    ${CORE_SOURCES}                     # The shared logic
#)

# EXECUTABLE 4: Inverse Kinematics Test
add_executable(IKTest
    src/tests/IKTest.cpp
    src/InverseKinematics.cpp
    src/Model.cpp
)

# EXECUTABLE 5: Trajectory Generation Test 
#add_executable(TrajGen_Sim_Test 
#    src/TrajGen_Sim_Test.cpp            # The shared logic
#    ${CORE_SOURCES})                    # The shared logic

# EXECUTABLE 6: Unit Test for TrajGen (GTest)
#add_executable(UnitTestsTrajGen
#    src/UnitTestsTrajGen.cpp
#    ${CORE_SOURCES}
#)

# -------------- TARGET INCLUDE DIRECTORIES ---------------
target_include_directories(Main PRIVATE
    ${CMAKE_SOURCE_DIR}/include/GLFW
)

# ---------------- TARGET LINK LIBRARIES ------------------
set(RENDER_LIBRARIES
    glfw
    OpenGL::GL
)

set(TEST_LIBRARIES
    GTest::gtest 
    GTest::gtest_main
    pthread
)

#target_link_libraries(IKTrajGenSimTest PRIVATE 
#    ${RENDER_LIBRARIES}
#    ${TEST_LIBRARIES}
#    dl 
#)

target_link_libraries(IKTest PRIVATE
    ${TEST_LIBRARIES}
)

target_link_libraries(Main PRIVATE
    ${RENDER_LIBRARIES}
)

#target_link_libraries(UnitTestsTrajGen PRIVATE 
#    ${RENDER_LIBRARIES}
#    ${TEST_LIBRARIES}
#    dl 
#)

# Link all required libraries (GLFW for window, OpenGL for rendering)
#target_link_libraries(TrajGenSimTest PRIVATE 
#    ${RENDER_LIBRARIES}
#    ${TEST_LIBRARIES}
#    dl 
#)

