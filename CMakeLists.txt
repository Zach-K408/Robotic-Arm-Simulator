cmake_minimum_required(VERSION 3.10)
project(RoboticArmSimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------- INCLUDE DIRECTORIES -------------
include_directories(
    ${GTEST_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# ---------------------- FIND PACKAGES -------------------
# Perfer newer OpenGL when available.
cmake_policy(SET CMP0072 NEW)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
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


# EXECUTABLE 2: Simulation App
#add_executable(IK_TrajGen_Sim_Test 
#    src/IK_TrajGen_Sim_Test.cpp         # The specific entry point
#    ${CORE_SOURCES}                     # The shared logic
#)


# EXECUTABLE 3: User Interface App
#add_executable(App
#    App.cpp
#    src/UserInput.cpp
#    src/Model.cpp
#    imgui/imgui.cpp
#    imgui/imgui_draw.cpp
#    imgui/imgui_tables.cpp
#    imgui/imgui_widgets.cpp
#    imgui/backends/imgui_impl_glfw.cpp
#    imgui/backends/imgui_impl_opengl3.cpp
#)

# EXECUTABLE 4: Inverse Kinematics Test
add_executable(Test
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
#target_include_directories(App PRIVATE
#usr/include/GLFW
#)

# ---------------- TARGET LINK LIBRARIES ------------------
set(RENDER_LIBARIES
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

#target_link_libraries(App PRIVATE
#    ${RENDER_LIBRARIES}
#    ${TEST_LIBRARIES}
#)

target_link_libraries(Test PRIVATE
    ${TEST_LIBRARIES}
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

