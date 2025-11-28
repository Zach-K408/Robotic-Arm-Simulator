#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <cmath>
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
    //-------------------------------
    //FOR TESTING WITH ANGLES IN DEG
    //-------------------------------
        struct PoseTarget { double a, b, c; };
        
        // Start angle {angle[1], angle[1], angle[2]
        PoseTarget StartAngle = { 0.0, 10, 170 }; 
        
        // End angle {angle[1], angle[1], angle[2]
        PoseTarget EndAngle   = { 0.0, 90, 0 }; 

        ArmConfig StartConfig = {{ StartAngle.a*M_PI/180, StartAngle.b*M_PI/180, StartAngle.c*M_PI/180 }};
        ArmConfig EndConfig = {{ EndAngle.a*M_PI/180, EndAngle.b*M_PI/180, EndAngle.c*M_PI/180 }};
    
    /*-------------------------------
    FOR TESTING WITH ANGLES IN RAD
    /-------------------------------
        ArmConfig StartConfig = {{ 0.0 , 1.40, 0.5}};
        ArmConfig EndConfig = {{ 1.57, 0.4, 2.4 }};
    */

    // Define duration and time step
    double Duration = 0.2; // second
    double dt = 0.001;      // second

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Duration, dt);

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Run simulation loop
    double StartTime = glfwGetTime();
    bool MovingForward = true;

    // Check path for errors
    if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
        std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
        return -1;
    }

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {
            if (TimeElapsed > Duration + 0.01) {    // + pause at end

                //swap start and end points
                ArmConfig temp = StartConfig;
                StartConfig = EndConfig;
                EndConfig = temp;
                MovingForward = !MovingForward;
                
                // reset clock
                StartTime = CurrentRealTime;
                TimeElapsed = 0.0;
                
                // generate new path
                Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Duration, dt);
            }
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