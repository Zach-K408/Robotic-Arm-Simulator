# Robotic Arm Simulator

## About the Repository
This repository simulates the inverse kinematics of a planar two-linked RR mechanism embedded 3D space by allowing rotation about the vertical axis that coincides with the base. The project consists of four main components: a graphical user interface (GUI) for specifying model and simulation parameters, a inverse kinematics (IK) module for solving the corresponding joint angles, a trajectory generation module for intepolating the path between two pose states, and a simulation module for visualizing the resulting motion. Additionally, the frameworks used are: ImGui for widget support, GLFW for window and context creation, and OpenGL for rendering.

### Graphical User Interface
This module provides an interface for users to control the model and simulation parameters of a two-linked RR mechanism.
The user has the option to choose the desired end-effector location (X,Y,Z), the simulation time, and desired elbow configuration either up or down. The entered values are saved to the Model and used in the inverse kinematics, trajectory generation, and simulation programs.

<p align="center">
  <img src="./assets/images/GUI.jpg" alt="Figure 1">
</p>

*Figure 1: Graphical user interface (GUI) for model and simulation parameter selection.*

Note: GUI.cpp bases off of example code from: https://github.com/ocornut/imgui/blob/master/examples/example_glfw_opengl3/main.cpp.

### Inverse Kinematics
This module solves the joint angles of a two-link RR mechanism for a desired end-effector position in 3D space using a closed-form algebraic solution. The mechanism is allowed to rotate about the vertical base-aligned Y-axis, while each revolute joint is constrained to rotate only about an axis perpendicular to the plane defined by the two links.

<p align="center">
  <img src="./assets/images/IK.png" alt="Figure 1">
</p>

*Figure 2: Illusration of the two-link RR mechanism coplanar with the X-Y plane. Retrieved from: https://www.daslhub.org/unlv/wiki/doku.php?id=2_link_kinematics.*

Note: The default value of link 1 (L1) is intentionally greater than link 2 (L2) to prevent the second link from colliding with the base (point "O" in figure 2).

The workspace class defines the reachable X,Y,Z positions of the end-effector. The joint angles class verifies whether the computed joint angles place the mechanism outside this workspace, evaluates both possible solutions (elbow-up and elbow-down), and stores the user-requested configuration only if it is valid.

### Trajectory Generation

### Simulation

Insert image of simulation with labeled axes <>

## How to Run

Inorder to run the project main you must have  

Download ImGui from https://github.com/ocornut/imgui (master branch) and place the required files into the following directory structure:

```
project/
├── imgui/
    ├── imgui.h
    ├── imgui.cpp
    ├── imgui_draw.cpp
    ├── imgui_widgets.cpp
    ├── imgui_tables.cpp
    ├── imgui_internal.h
    ├── imstb_rectpack.h
    ├── imstb_textedit.h
    ├── imstb_truetype.h
    ├── backends/
        ├── imgui_impl_glfw.cpp
        ├── imgui_impl_glfw.h
        ├── imgui_impl_opengl3.cpp
        ├── imgui_impl_opengl3.h
        ├── imgui_impl_opengl3_loader.h
```
### Linux
Install `g++` from GNU Compiler Collection: 
```
sudo apt update
sudo apt install g++
```
Install CMake:
```
sudo apt install cmake
```
Install GLFW:
```
sudo apt install libglfw3-dev
```
Install OpenGL3:
```
sudo apt install libgl1-mesa-dev
sudo apt install mesa-utils
```
Inside the project root directory, open a command window and run:
```
mkdir build
cd build
cmake ..
make 
```
<p>Note: only run `mkdir build` if build folder doesn't exist. </p>

If your executable is named "app", run:
```
./app.exe
```

### Windows
Install `g++` from MinWG: 

1. Visit: https://www.msys2.org/
2. Download: msys2-x86_64-latest.exe
3. Run the installer.
4. Specify installation path.
5. Select "Finish".
6. Add the MinGW-w64 toolchain by running the following command:
```
pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
```
7. Add the path of MinGW `bin` folder to your `PATH` environment variable.
    - In the Start menu, search for "environment".
    - Select "Edit the system environment variables...".
    - Inside "User variables..." section, click on the row for Path and select "Edit".
    - Select "New".
    - Add the path of your MinGW `bin` folder. For example, if you installed MSYS2 to the folder C:\msys64, add the following path to your Path variable. Otherwise, replace C:\msys64 with the directory to which you installed MSYS2.
    ```
    C:\msys64\mingw64\bin
    ```
    - Select "OK". 

Install CMake:

1. Go to https://cmake.org/download/ and select the latest Windows x64 Installer.
2. Download and run the .msi installer.
3. Verify installation by running:
```
cmake --version
```

Install GLFW:

1. Download pre-compiled binaries from https://www.glfw.org/download.html.
2. Store in a convient locations such as:
```
C:\glfw
```
3. Include path to lib-mingw-w64 and GLFW in your build file.

Open command line and run:
```
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

To launch application named "app" run:
```
./app.exe
```
### MacOS

Install `g++` from Command-Line Tools:
```
xcode-select --install
```
Install Homebrew:

```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
```

Install CMake:

```
brew install cmake
```

Install GLFW:

```
brew install glfw
```

Inside the project root directory, open a command window and run:
```
mkdir build
cd build
cmake ..
make 
```
<p>Note: only run `mkdir build` if build folder doesn't exist. </p>

If your executable is named "app", run:
```
./app.exe
```

## Dependencies

### Build
- A compiler supporting version C++17 or later is required.
- CMake version 3.10 or later is required.
- GLFW version 3.3 or later is required.
- OpenGL version 3.0 or later is required.
- ImGui files from https://github.com/ocornut/imgui master branch:
    - imgui.h
    - imgui.cpp
    - imgui_draw.cpp
    - imgui_widgets.cpp
    - imgui_tables.cpp
    - imgui_internal.h
    - imstb_rectpack.h
    - imstb_textedit.h
    - imstb_truetype.h
    - imgui_impl_glfw.cpp
    - imgui_impl_glfw.h
    - imgui_impl_opengl3.cpp
    - imgui_impl_opengl3.h
    - imgui_impl_opengl3_loader.h

### Runtime
- `<iostream>` 
- `<stdio>`
- `<string>` 
- `<cmath>`

# Inverse Kinematics Solver

This program solves the joint angles of a two-link RR mechanism for a desired end-effector position in 3D space using a closed-form algebraic solution. The mechanism is allowed to rotate about the vertical base-aligned Y-axis, while each revolute joint is constrained to rotate only about an axis perpendicular to the plane defined by the two links.

The workspace class defines the reachable X,Y,Z positions of the end-effector, as defined in figure #. The inverse kinematics class verifies whether the computed joint angles place the mechanism outside this workspace, evaluates both possible solutions (elbow-up and elbow-down), and stores the user-requested configuration only if it is valid.

Note: It is assumed that link 1 (L1) is greater than link 2 (L2) or else the second link can collide with the base.
# Objectives
- Inverse kinematic solver for two-linked RR mechanism.
- Tragectory generator
- Graphical user-interface
- Graphical simulator

# Styling
- Pascal Naming Convention (i.e. FirstName).
- Space above each comment section or line.
- Max line length of 80 characters.
- Header for include statements, class and function definitions. 

# How to Compile the programs Using CMakeList
1. Open Git bash in the prject folder
2. Go to build folder:
    - cd build
3. Configure the project:
    - cmake ..
4. Compile the code:
    - make

# How to install CMake & OpenGL and run the simulator
1. To download and install build tools (CMake, Make, G++) and install graphics drivers (OpenGL, GLFW) (in the main repository):
    - bash SetupEnv.sh
2. To compile and run the simulation with IK + TrajGen + Simulation:
    - bash Run_IK_TrajGen_Sim_Test.sh
    To compile and run the simulation with IK only:
    - bash Run_IK_Test.sh
    To compile and run the simulation with Trajectory Generation + Simulation:
    - bash Run_TrajGen_Sim_Test.sh
    To compile and run the unit tests:
    - bash Run_Unit_Tests.sh