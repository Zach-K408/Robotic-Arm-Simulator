cmake_minimum_required(VERSION 3.10)
project(robotic_arm_simulator_ LANGUAGES CXX) 

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(
    ${CMAKE_SOURCE_DIR}/imgui
    ${CMAKE_SOURCE_DIR}/src
)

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

# --------------------------------- Linux -------------------------------------
if (UNIX AND NOT APPLE)
  message(STATUS "Configuring for Linux")
  
  find_package(glfw3 REQUIRED)
  find_package(OpenGL REQUIRED)

  target_include_directories(app PRIVATE
    usr/include/GLFW
  )

  target_link_libraries(app
    glfw
    OpenGL::GL
  )

# -------------------------- Windows (MinGW-w64) ------------------------------
elseif (WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  message(STATUS "Configuring for Windows / MinGW-w64")

  set(GLFW_ROOT "C:/GLFW/glfw-3.4.bin.WIN64")

  target_include_directories(app PRIVATE
    ${GLFW_ROOT}/include
  )

  target_link_directories(app PRIVATE
    ${GLFW_ROOT}/lib-mingw-w64
  )

  target_link_libraries(app
    ${GLFW_ROOT}/lib-mingw-w64/libglfw3.a          
    opengl32       
  )

# -------------------------------- MacOS --------------------------------------
elseif(APPLE)
  message(STATUS "Configuring for MacOS")

  find_library(COCOA_LIBRARY Cocoa)
  find_library(IOKIT_LIBRARY IOKit)
  find_library(COREVIDEO_LIBRARY CoreVideo)
  find_library(OPENGL_LIBRARY OpenGL)

  set(GLFW_ROOT "/opt/homebrew")

  target_include_directories(app PRIVATE
    ${GLFW_ROOT}/include
  )

  target_link_directories(app PRIVATE
    ${GLFW_ROOT}/lib
  )

  target_link_libraries(app
    glfw
    ${COCOA_LIBRARY}
    ${IOKIT_LIBRARY}
    ${COREVIDEO_LIBRARY}
    ${OPENGL_LIBRARY}
  )

endif()
