cmake_minimum_required(VERSION 3.10)
project(RoboticArmSim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SETUP GOOGLE TEST (DOWNLOAD AUTOMATICALLY)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# EXPLICITLY ADD GTEST INCLUDES
include_directories(
    ${googletest_SOURCE_DIR}/googletest/include
)

# Prevent GTest from overriding compiler settings 
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# FIND PACKAGES
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(GTest)                 # for testing

# INCLUDE DIRECTORIES
include_directories(
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# DEFINE SHARED LOGIC
file(GLOB CORE_SOURCES
    "src/Math/*.cpp" 
    "src/Graphics/*.cpp"
    "src/Model.cpp"
    "src/glad.c"
)

# =========================================================
# EXECUTABLE 1: The Main Simulator App
# =========================================================
add_executable(IK_TrajGen_Sim_Test 
    src/IK_TrajGen_Sim_Test.cpp         # The specific entry point
    ${CORE_SOURCES}                     # The shared logic
)

target_link_libraries(IK_TrajGen_Sim_Test 
    PUBLIC 
    glfw 
    OpenGL::GL
    dl 
    pthread
)

# =========================================================
# EXECUTABLE 2: The IK Test 
# =========================================================
add_executable(IK_Test 
    src/IK_Test.cpp                     # The specific entry point
    ${CORE_SOURCES}                     # The shared logic
)

target_link_libraries(IK_Test 
    PUBLIC 
    glfw 
    OpenGL::GL
    dl 
    pthread
)

# =========================================================
# EXECUTABLE 3: The Trajectory Generation Test 
# =========================================================
add_executable(TrajGen_Sim_Test 
    src/TrajGen_Sim_Test.cpp            # The shared logic
    ${CORE_SOURCES})                    # The shared logic

# Link all required libraries (GLFW for window, OpenGL for rendering)
target_link_libraries(TrajGen_Sim_Test
    PUBLIC 
    glfw 
    OpenGL::GL
    dl 
    pthread
)


# =========================================================
# EXECUTABLE 4: Unit Tests for IK (GTest)
# =========================================================
add_executable(UnitTestsIK
    src/UnitTestsIK.cpp 
    ${CORE_SOURCES}
)

target_link_libraries(UnitTestsIK 
    PRIVATE 
    gtest_main
    glfw 
    OpenGL::GL 
    dl 
    pthread
)
# =========================================================
# EXECUTABLE 5: Unit Test for TrajGen (GTest)
# =========================================================
add_executable(UnitTestsTrajGen
    src/UnitTestsTrajGen.cpp
    ${CORE_SOURCES}
)

target_link_libraries(UnitTestsTrajGen 
    PRIVATE 
    gtest_main
    glfw 
    OpenGL::GL 
    dl 
    pthread
)
    
enable_testing()
add_test(NAME GoogleTests COMMAND UnitTests)
