cmake_minimum_required(VERSION 3.10)
project(RoboticArmSim)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

# Includes for GLM, GLAD, and all project headers
include_directories(
    ${PROJECT_SOURCE_DIR}/assets    
    ${PROJECT_SOURCE_DIR}/header
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/src
)

# Gathers all source files: Graphics, Trajectory, Inverse Kinematics, and glad.c
file(GLOB_RECURSE SHARED_SOURCES 
    "src/Math/*.cpp" 
    "src/Graphics/*.cpp"
    "source/*.cpp"  
    "src/glad.c"
    "src/Utils.h"
)

# Create the final executable
add_executable(RoboticArmSim src/main.cpp ${SHARED_SOURCES} ${IMGUI_SOURCES})

# Link all required libraries (GLFW for window, OpenGL for rendering)
target_link_libraries(RoboticArmSim 
    PUBLIC 
    glfw 
    OpenGL::GL
    $<$<PLATFORM_ID:Linux>:dl> 
)

# Create the final executable
add_executable(main_ik_test src/main_ik_test.cpp ${SHARED_SOURCES} ${IMGUI_SOURCES})

# Link all required libraries (GLFW for window, OpenGL for rendering)
target_link_libraries(main_ik_test 
    PUBLIC 
    glfw 
    OpenGL::GL
    $<$<PLATFORM_ID:Linux>:dl> 
)

# Create the final executable
add_executable(TrajTest src/main_trajectory_test.cpp ${SHARED_SOURCES} ${IMGUI_SOURCES})

# Link all required libraries (GLFW for window, OpenGL for rendering)
target_link_libraries(TrajTest
    PUBLIC 
    glfw 
    OpenGL::GL
    $<$<PLATFORM_ID:Linux>:dl> 
)