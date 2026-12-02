# Robotic Arm Simulator

## About the Repository
This repository simulates the inverse kinematics of a planar two-linked RR mechanism embedded 3D space by allowing rotation about the vertical axis that coincides with the base. The project consists of four main components: a graphical user interface (GUI) for specifying model and simulation parameters, a inverse kinematics (IK) module for solving the corresponding joint angles, a trajectory generation module for interpolating the path between two pose states, and a simulation module for visualizing the resulting motion. Additionally, the frameworks used are: ImGui for widget support, GLFW for window and context creation, and OpenGL for rendering.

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
  <img src="./assets/images/IK.png" alt="Figure 2">
</p>

*Figure 2: Illustration of the two-link RR mechanism coplanar with the X-Y plane. Retrieved from: https://www.daslhub.org/unlv/wiki/doku.php?id=2_link_kinematics.*

Note: The default value of link 1 (L1) is intentionally greater than link 2 (L2) to prevent the second link from colliding with the base (point "O" in figure 2).

The workspace class defines the reachable X,Y,Z positions of the end-effector. The joint angles class verifies whether the computed joint angles place the mechanism outside this workspace, evaluates both possible solutions (elbow-up and elbow-down), and stores the user-requested configuration only if it is valid.

### Trajectory Generation
This module is responsible for creating a smooth and continuous motion profile between two position in angles, from the current to the desired target position.

  - Cubic Interpolation: Used to calculate coefficients for the cubic polynomials q(t) = a_0 + a_2*t^2 + a_3*t^3, to interpolate joint angles over a chosen duration.
  - Boundary constraints: Both at the start and the end, the velocity is set to 0 to ensure stability and smooth stopping for each new trajectory.
  - TrajectoryPoint: A discrete vector of TrajectoryPoint object containing position, velocity and acceleration at each time step dt.

### Simulation
The simulation module acts as the central coordinator for the runtime environment.

  - Time Management: keeps the simulation running smoothly in real-time.
  - Motion: it updates the arm's position at every frame using the calculated trajectory from the Trajectory Generation module.

<p align="center">
  <img src="./assets/images/TrajGenSimDebugAxisRecording.gif" alt="TrajGenSimDebugAxisRecording">
</p>
*Figure 3: Shows a demo of the simulation with the debugging axis added.*

## Renderer

This engine draws the robotic arm in 3D space using the OpenGL library.

  - Graphics: built on OPenGL 3.3 for high-performance
  - 3D loader: uses a custom parser to load STL files to construct the arm.
  - Shaders: handles the math requirest to position and color the 3D models.
  - Debug Axes: Renders coordinate frames at every joint to verify that the math matches the 3D models.

## Main app display:

<p align="center">
  <img src="./assets/images/Main.png" alt="Main">
</p>

*Figure 4: This is the Main app

## How to Run

To run the robotic arm simulation follow the procedure below corresponding to the operating system in use. Please note that if you are using an OS other than Linux/WSL you will have to modify the CMakeList.txt, so CMake can find the correct dependencies on your computer. The build requires that you have a C++ compatible compiler of version C++17 or later, a version of CMake 3.10 or later, and a GLFW version 3.3 or later.

The ImGui dependencies have been retrieved from https://github.com/ocornut/imgui (master branch) and placed in `./include/imgui`.

### Linux
Install `g++` from GNU Compiler Collection: 
```
sudo apt update
sudo apt install g++
g++ --version
```
Install CMake:
```
sudo apt install cmake
cmake --version
```
Install GLFW:
```
sudo apt install libglfw3-dev
apt show libglfw3-dev
```
Install OpenGL3:
```
sudo apt install libgl1-mesa-dev
sudo apt install mesa-utils
apt show libgl1-mesa-dev
apt show mesa-utils
```
Inside the project root directory, open a command window and run:
```
mkdir build
cd build
cmake ..
make 
```
Note: only run `mkdir build` if build folder doesn't exist. If you need to remove the build folder you can run `rm -rf build`.

Now to launch the executables, run:
```
./Main
./TrajGenSimDebugAxis
./UnitTestTrajGen
./IKTest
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
pacman -S --needed base-devel mingw-w64-x86_64-toolchain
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

Note: Make sure the environment in use (i.e. VSCode) can find the compiler.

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
C:\GLFW
```
3. Ensure CMake can find the required GLFW libraries.
```
glfw-3.4.bin.WIN64\lib-mingw-w64
```

Note: OpenGL is already installed on modern Windows OS.

Open command line and run:
```
mkdir build
cd build
cmake -G "MinGW Makefiles" ..
mingw32-make
```

Note: only run `mkdir build` if build folder doesn't exist. If you need to remove the build folder you can run `rm -rf build`.

To launch main executable, run:
```
./Main.exe
./TrajGenSimDebugAxis.exe
./UnitTestTrajGen.exe
./IKTest.exe
```
### MacOS

Install C++ compatible compiler (Clang) from Command Line Tools:
```
xcode-select --install
clang++ --version
```

Install Homebrew:
```
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
brew --version
```

Install CMake:
```
brew install cmake
cmake --version
```

Install GLFW:
```
brew install glfw
glfwinfo
```

Note: OpenGL is already installed on modern MacOS.

Inside the project root directory, open a command window and run:
```
mkdir build
cd build
cmake ..
make 
```
Note: only run `mkdir build` if build folder doesn't exist. If you need to remove the build folder you can run `rm -rf build`.

To launch main executable, run:
```
./Main
./TrajGenSimDebugAxis
./UnitTestTrajGen
./IKTest
```

## Class Hierarchy Diagram

<p align="center">
  <img src="./assets/images/ClassHierarcyDiagram.png" alt="Figure 3">
</p>

*Figure 3: UML Class Hierarcy Diagram.*
## Dependencies

### Build
- A compiler supporting version C++17 or later is required.
- CMake version 3.10 or later is required.
- GLFW version 3.3 or later is required.
- OpenGL version 3.0 or later is recommended.

### Runtime
- `<iostream>` 
- `<stdio>`
- `<cmath>`
- `<algorithm>`

## (Optional) Automatically Install G++, CMake and OpenGL, and Run a Simulator (Linux/WSL only)
1. To download and install build tools (CMake, Make, G++) and install graphics drivers (OpenGL, GLFW) (in the main repository):
    - bash SetupEnv.sh
2. To compile and run the Simulation + Inverse Kinematics + Trajjectory Generation + GUI:
    - bash RunMain.sh
    To compile and run the unit test for Inverse Kinematics:
    - bash RunUnitTestIK.sh
    To compile and run the Simulation with Trajectory Generation + Simulation + Debugging Axis:
    - bash RunTrajGenSimDebugAxis.sh
    To compile and run the unit test Trajectory Generation:
    - bash RunUnitTestTrajGen.sh