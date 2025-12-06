cmake_minimum_required(VERSION 3.10)
project(RoboticArmSim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. FIND PACKAGES
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
find_package(GTest) # Optional, strictly for testing

# 2. INCLUDE DIRECTORIES
# Tells the code where to find headers
include_directories(
    ${CMAKE_SOURCE_DIR}/header
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# 3. DEFINE SHARED LOGIC
# Crucial: We DO NOT include main.cpp, main_ik_test.cpp, or unit_test.cpp here.
# We only include the "library" files that every app needs.
file(GLOB CORE_SOURCES 
    "src/Math/*.cpp" 
    "src/Graphics/*.cpp"
    "src/Model.cpp"
    "src/glad.c"
)

# =========================================================
# EXECUTABLE 1: The Main Simulator App
# =========================================================
add_executable(RoboticArmSim 
    src/main.cpp       # The specific entry point
    ${CORE_SOURCES}    # The shared logic
)

target_link_libraries(RoboticArmSim 
    PUBLIC 
    glfw 
    OpenGL::GL
    dl 
    pthread
)

# =========================================================
# EXECUTABLE 2: The IK Test 
# =========================================================
if(EXISTS "${CMAKE_SOURCE_DIR}/src/main_ik_test.cpp")
    add_executable(main_ik_test 
        src/main_ik_test.cpp 
        ${CORE_SOURCES}
    )

    target_link_libraries(main_ik_test 
        PUBLIC 
        glfw 
        OpenGL::GL
        dl 
        pthread
    )
endif()

# =========================================================
# EXECUTABLE 3: The Trajectory Generation Test 
# =========================================================
if(EXISTS "${CMAKE_SOURCE_DIR}/src/main_trajectory_test.cpp")
    add_executable(TrajTest src/main_trajectory_test.cpp ${CORE_SOURCES})

    # Link all required libraries (GLFW for window, OpenGL for rendering)
    target_link_libraries(TrajTest
        PUBLIC 
        glfw 
        OpenGL::GL
        dl 
        pthread
    )
endif()

# =========================================================
# EXECUTABLE 4: Unit Tests (GTest)
# =========================================================
if(GTest_FOUND)
    add_executable(run_tests 
        src/unit_test.cpp 
        ${CORE_SOURCES}
    )

    target_link_libraries(run_tests 
        PRIVATE 
        GTest::gtest 
        GTest::gtest_main
        glfw 
        OpenGL::GL 
        dl 
        pthread
    )
    
    # Allows you to run "make test"
    enable_testing()
    add_test(NAME GoogleTests COMMAND run_tests)
endif()