cmake_minimum_required(VERSION 3.10)
project(RoboticArmSimulation LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------------------- INCLUDE DIRECTORIES -------------
include_directories(
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/include/imgui
)

# ---------------------- FIND PACKAGES ----------------------------------------
# Perfer newer OpenGL when available.
cmake_policy(SET CMP0072 NEW)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GTest)
find_package(Threads)

# ---------------------- SOURCE MANAGEMENT ------------------------------------
# Get ALL cpp files in src/ (recursively)
file(GLOB_RECURSE ALL_SRC_CPP "src/*.cpp")

# Get ONLY the Test files
file(GLOB_RECURSE TEST_SOURCES "src/Tests/*.cpp")

# Get ALL the cpp files EXCEPT the test files
file(GLOB_RECURSE MAIN_SOURCES
    src/Graphics/*.cpp
    src/GUI/*.cpp
    src/Math/*.cpp
    src/Model.cpp
    src/glad.c
)

# Create the "Shared Logic" list
set(SHARED_SOURCES ${ALL_SRC_CPP})
list(REMOVE_ITEM SHARED_SOURCES ${TEST_SOURCES})

# Add GLAD (C file) to shared logic
list(APPEND SHARED_SOURCES "${CMAKE_SOURCE_DIR}/src/glad.c")

# Define ImGui Sources manually (as they are in include/)
set(IMGUI_SOURCES
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_draw.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_tables.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/imgui_widgets.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/backends/imgui_impl_glfw.cpp
    ${CMAKE_SOURCE_DIR}/include/imgui/backends/imgui_impl_opengl3.cpp
)

# ---------------------- EXECUTABLES ------------------------------------------
# EXECUTABLE 1: Main Robotic Arm Simulation
add_executable(Main
    Main.cpp
    ${MAIN_SOURCES}
    ${IMGUI_SOURCES}
)

target_link_libraries(Main PUBLIC
    glfw
    OpenGL::GL
    dl
    Threads::Threads
)
# EXECUTABLE 2: Inverse Kinematics Test
if(GTest_FOUND)
    enable_testing()
    
    add_executable(IKTest
        src/tests/IKTest.cpp
        src/Math/InverseKinematics.cpp
        src/Model.cpp
    )

    # Link GTest and standard libs
    target_link_libraries(IKTest PUBLIC
        GTest::gtest
        GTest::gtest_main
        glfw
        OpenGL::GL
        dl
        Threads::Threads
    )
endif()

#[=[
# EXECUTABLE 3: Unit Test Trajectory Generation (GTest)
add_executable(UnitTestTrajGen
    src/Tests/UnitTestTrajGen.cpp
    ${SHARED_SOURCES}
    ${IMGUI_SOURCES}
)
target_link_libraries(UnitTestTrajGen PUBLIC 
    glfw 
    OpenGL::GL 
    dl 
    Threads::Threads
    GTest::gtest        
    GTest::gtest_main
)        
]=]

#[=[
# EXECUTABLE 4: Main Robotic Arm Simulation Without GUI
add_executable(TrajGenSim
    src/Tests/TrajGenSim.cpp
    ${SHARED_SOURCES}
    ${IMGUI_SOURCES}
)

target_link_libraries(TrajGenSim PUBLIC
    glfw
    OpenGL::GL
    dl
    Threads::Threads
)
]=]

# -------------- TARGET INCLUDE DIRECTORIES -----------------------------------
target_include_directories(Main PRIVATE
    ${CMAKE_SOURCE_DIR}/include/GLFW
)
#[=[
# ---------------- TARGET LINK LIBRARIES --------------------------------------
set(RENDER_LIBRARIES
    glfw
    OpenGL::GL
)

set(TEST_LIBRARIES
    GTest::gtest 
    GTest::gtest_main
    pthread
)

target_link_libraries(Main PRIVATE
    ${RENDER_LIBRARIES}
)

target_link_libraries(IKTest PRIVATE
    ${TEST_LIBRARIES}
)

#target_link_libraries(IKTrajGenSimTest PRIVATE 
#    ${RENDER_LIBRARIES}
#    ${TEST_LIBRARIES}
#    dl 
#)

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

enable_testing()
add_test(NAME GoogleTests COMMAND UnitTests)
]=]