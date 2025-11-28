#include <iostream>
#include <vector>
#include <cmath> // Needed for std::abs if you use the max duration later
#include "../header/Renderer.h"
#include "../header/DataModel.h"
#include "../header/InverseKinematics.h"
#include "../header/Utils.h"
#include "../header/Trajectory.h"

using namespace Mech524;

int main() {
    // Setup graphics and invese kinematics classes--- 1. SETUP GRAPHICS & IK CLASSES ---
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;
    InverseKinematics::JointAngles IK_Solver;

    // Configure Robot Dimensions
    IK_Solver.UI.L0 = 0.15; // Base Height Offset
    IK_Solver.UI.L1 = 1.0;  // Link 1 Length
    IK_Solver.UI.L2 = 1.0;  // Link 2 Length

    // Configure Renderer Links (GPU Buffers)
    Simulator.SetupLink(0, "Base.stl", IK_Solver.UI.L0);
    Simulator.SetupLink(1, "Link.stl", IK_Solver.UI.L1);
    Simulator.SetupLink(2, "Link.stl", IK_Solver.UI.L2);
    /*
    // Fine the motion in cartesian coordinates
    struct PoseTarget { double x, y, z; };
    
    // Start Position {x, y, z} (y is up/down)
    PoseTarget StartPos = { 0.0, -0.15, 1.5 }; 
    
    // End Position {x, y, z}}
    PoseTarget EndPos   = { 0.0, -0.15, -1.5 }; 

    // Solve Inverse Kinematic and generate the part 
    // Solve for start angle
    IK_Solver.UI.Position = ElbowConfiguration::Down;
    IK_Solver.UI.Xe = StartPos.x; 
    IK_Solver.UI.Ye = StartPos.y; 
    IK_Solver.UI.Ze = StartPos.z;
    IK_Solver.Execute();
    ArmConfig StartConfig = {{ IK_Solver.S.Theta0, IK_Solver.S.Theta1, IK_Solver.S.Theta2 }};

    // Solve for end angles
    IK_Solver.UI.Xe = EndPos.x; 
    IK_Solver.UI.Ye = EndPos.y; 
    IK_Solver.UI.Ze = EndPos.z;
    IK_Solver.Execute();
    ArmConfig EndConfig = {{ IK_Solver.S.Theta0, IK_Solver.S.Theta1, IK_Solver.S.Theta2 }};
    */
    
    ArmConfig StartConfig = {{ 0, 1.57, 0}};
    ArmConfig EndConfig = {{ 3.14, 1.57, 0 }};
    // Define duration and time step
    double Duration = 5.0; // second
    double dt = 0.01;      // second

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Duration, dt);

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Run simulation loop
    double StartTime = glfwGetTime();

    // Check path for errors
    if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
        std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
        return -1;
    }

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration + 2.0) { // +2.0s pause at end
            StartTime = glfwGetTime();
            TimeElapsed = 0.0;
        }

        // Get Pose using time-based indexing
        int TargetIndex = (int)(TimeElapsed / dt);
        ArmConfig CurrentPose;
        
        if (TargetIndex < Path.size()) {
            CurrentPose = Path[TargetIndex].Position;
        } else {
            CurrentPose = EndConfig; 
        }

        Simulator.Render(CurrentPose);
    }

    return 0;
}