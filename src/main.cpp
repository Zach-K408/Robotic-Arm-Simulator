/******************************************************************************
* File: main.cpp
* Purpose: Entry point for the Robotic Arm Simulator.
* Description: Sets up the simulation environment, defines Cartesian targets,
* solves Inverse Kinematics, generates trajectories, and runs
* the main rendering loop.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <cmath> 
#include "../header/Renderer.h"
#include "../header/DataModel.h"
#include "../header/InverseKinematics.h"
#include "../header/Utils.h"
#include "../header/Trajectory.h"

using namespace Mech524;

/******************************* OBJECT DEFINITIONS **************************/

// Target position in terms of Cartesian coordinates
    //struct PoseTargetXYZ { double x, y, z; };

/********************************** MAIN *************************************/
int main() {
    // Initialize Graphics and Kinematics Modules
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;
    InverseKinematics::JointAngles IK_Solver;

    // Configure Robot Dimensions
    IK_Solver.UI.L0 = 0.15; // Base Height Offset
    IK_Solver.UI.L1 = 1.0;  // Link 1 Length
    IK_Solver.UI.L2 = 1.0;  // Link 2 Length

    // Configure Renderer Links (Map geometry to Links)
    Simulator.SetupLink(0, "Base.stl", IK_Solver.UI.L0);
    Simulator.SetupLink(1, "Link.stl", IK_Solver.UI.L1);
    Simulator.SetupLink(2, "Link.stl", IK_Solver.UI.L2);

    // Define Waypoints in Cartesian Targets, (x, y, z) and y is vertical
    std::vector<PoseTargetXYZ> TargetsXYZ = {
        { 0.0   , 2.15  , 0.0   }, // Start Position 
        { 2.0   , 0.15  , 0.0   },  
        { 0.0   , 2.15  , 0.0   },
        { 0.0   , 0.15  , 2.0   },
        { 0.0   , 2.15  , 0.0   },
        { -2.0  , 0.15  , 0.0   },
        { 0.0   , 2.15  , 0.0   },
        { 0.0   , 0.15  , -2.0  }  // End Position
    };
    
    std::vector<ArmConfig> TargetsRAD(TargetsXYZ.size());;
    
    // std::cout << "from main.cpp (x, y, z): " << TargetsXYZ[0].x << ", " << TargetsXYZ[0].y << ", " << TargetsXYZ[0].z << std::endl;
    // std::cout << "from main.cpp (x, y, z): " << TargetsXYZ[1].x << ", " << TargetsXYZ[1].y << ", " << TargetsXYZ[1].z << std::endl;

    // Solve Inverse Kinematic
    IK_Solver.UI.Position = ElbowConfiguration::Up;

    for (int i = 0; i < TargetsXYZ.size(); i++){
        IK_Solver.UI.Xe = TargetsXYZ[i].x; 
        IK_Solver.UI.Ye = TargetsXYZ[i].y; 
        IK_Solver.UI.Ze = TargetsXYZ[i].z;   
        IK_Solver.Compute();
        TargetsRAD[i] = {{IK_Solver.S.Theta0, IK_Solver.S.Theta1, IK_Solver.S.Theta2}};
        // Debug output for solved angles
        std::cout << "From For main.cpp " << i << " (deg): " << IK_Solver.S.Theta0*180/M_PI << ", " << IK_Solver.S.Theta1*180/M_PI << ", " << IK_Solver.S.Theta2*180/M_PI << std::endl;
    }

    // Simulation Loop Setup
    // Initialize First Step
    ArmConfig StartConfig = TargetsRAD[0];
    ArmConfig EndConfig = TargetsRAD[1];
   
    // Define duration and time step
    double Duration = 0.5;  // seconds
    double dt = 0.001;      // seconds

    std::vector<Math::TrajectoryPoint> Path;

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Check for IK failures (NaN)
    if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
        std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
        return -1;
    }

    // Run simulation loop
    double StartTime = glfwGetTime();
    bool MovingForward = true;
    int LoopSize = TargetsXYZ.size() - 1;
    int LoopCount = 0;      // Current Target Index

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {       
            if (TimeElapsed > Duration + 0){    // + pause at end
                
                // Reset loop if we exceed the number of targets
                if (LoopCount == LoopSize){
                    LoopCount = 0;
                } else {
                    LoopCount++;
                }
              
                // connect start and end points to loop
                StartConfig = EndConfig;
                EndConfig = TargetsRAD[LoopCount];
                MovingForward = !MovingForward;

                // reset clock
                StartTime = CurrentRealTime;
                TimeElapsed = 0.0;
                std::cout << "main.cpp: LoopCount: " << LoopCount << " && LoopSize: " << LoopSize << std::endl;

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