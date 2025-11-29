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
    - bash Run.sh
    To compile and run the simulation with Inverse Kinematics + Render only
    - bash Run1.sh
    To compile and run the simulation with Trajectory Generation + Render only
    - bash Run2.sh