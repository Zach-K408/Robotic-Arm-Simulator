cmake_minimum_required(VERSION 3.10)
project(RoboticArmSim)

# Setup C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# External Libraries (OpenGL and GLFW)
# Both need to be installed locally
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

# Include Directories
include_directories(
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/assets
)

# Gather all source files
file(GLOB_RECURSE SOURCE "src/*.cpp")

# Add ImGui source files
set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/include/imgui")
file(GLOB IMGUI_SOURCES "${IMGUI_DIR}/*.cpp" "${IMGUI_DIR}/backends/*.cpp")

# Create the executable
add_executable(RoboticArmSim ${SOURCE} ${IMGUI_SOURCES})

#Link libraries
target_link_libraries(RoboticArmSim
    PUBLIC
    glfw
    OpenGL::GL
)