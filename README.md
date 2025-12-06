## About the Program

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

# How to Compile and Run both programs Using CMakeList
1. Open Git bash in the prject folder
2. Go to build folder: type "cd build"
3. Configure the project: type "cmake .."
4. Compile the code: type "make"
5. To run the program:
    - OpenGL Simulator: "./RoboticArmSim"

# How to install CMake & OpenGL and run the simulator
1. To download and install build tools (CMake, Make, G++) and install graphics drivers (OpenGL, GLFW)
    - bash SetupEnv.sh
2. To compile and run the simulation with IK + TrajGen + Render
    - bash run.sh
    To compile and run the simulation with Inverse Kinematics + Render only
    - bash run1.sh
    To compile and run the simulation with Trajectory Generation + Render only
    - bash run2.sh


