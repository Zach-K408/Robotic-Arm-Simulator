cmake_minimum_required(VERSION 3.10)
project(RoboticArmSim)

# Setup C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# External Libraries (OpenGL and GLFW)
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

# Include Directories
include_directories(
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/assets
    ${PROJECT_SOURCE_DIR}/header
)

# Gather Sources
file(GLOB_RECURSE SOURCES 
    "src/*.cpp" 
    "src/*.c"
    "source/*.cpp"
    "source/*.c"
)

# Create Executable
add_executable(RoboticArmSim ${SOURCES} ${IMGUI_SOURCES})

# Link Libraries
target_link_libraries(RoboticArmSim 
    PUBLIC 
    glfw 
    OpenGL::GL
    $<$<PLATFORM_ID:Linux>:dl> 
)