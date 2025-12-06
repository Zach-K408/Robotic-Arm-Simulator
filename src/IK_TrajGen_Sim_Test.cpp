/******************************************************************************
* File:         IK_TrajGen_Sim_Test.cpp
* Purpose:      Entry point for the Robotic Arm Simulator.
* Description:  Sets up the simulation environment, defines Cartesian targets,
*               solves Inverse Kinematics, generates trajectories, and runs
*               the main rendering loop.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <cmath> 
#include "Renderer.h"
#include "Model.h"
#include "InverseKinematics.h"
#include "Utils.h"
#include "Trajectory.h"

using namespace Mech524;
using namespace InverseKinematics;

/********************************** MAIN *************************************/

int main() {

    // Initialize Graphics and Kinematics Modules
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;

    // Create Model
    Model RobotModel;

    // Initialize Solver
    JointAngles IK_Solver(RobotModel);
    
    // Get Parameters Accessor
    auto& Params = RobotModel.GetParameters();

    // Configure Robot Dimensions
    Params.L0 = 0.15; // Base Height Offset
    Params.L1 = 1.0;  // Link 1 Length
    Params.L2 = 1.0;  // Link 2 Length

    // Configure Renderer Links (Map geometry to Links)
    Simulator.SetupLink(0, "Base.stl", Params.L0);
    Simulator.SetupLink(1, "Link.stl", Params.L1);
    Simulator.SetupLink(2, "Link.stl", Params.L2);

    // Define Waypoints in Cartesian Targets, (x, y, z)
    std::vector<PoseTargetXYZ> TargetsXYZ = {
        { 0.0   , 2.0  , 0.0   }, // Start Position 
        { 2.0   , 0.0  , 0.0   },  
        { 0.0   , 2.0  , 0.0   },
        { 0.0   , 0.0  , 2.0   },
        { 0.0   , 2.0  , 0.0   },
        { -2.0  , 0.0  , 0.0   },
        { 0.0   , 2.0  , 0.0   },
        { 0.0   , 0.0  , -2.0  }  // End Position
    };
    
    std::vector<ArmConfig> TargetsRAD(TargetsXYZ.size());
    
    // Solve Inverse Kinematic
    Params.Position = ElbowConfiguration::Up;

    for (int i = 0; i < TargetsXYZ.size(); i++){
        // Update Model Parameters
        Params.Xe = TargetsXYZ[i].x; 
        Params.Ye = TargetsXYZ[i].y; 
        Params.Ze = TargetsXYZ[i].z;   
        
        // Execute Solver
        IK_Solver.Execute();
        
        // Get Solution
        auto& Sol = RobotModel.GetSolution();

        TargetsRAD[i] = {{Sol.Theta0, Sol.Theta1, Sol.Theta2}};
        
        // Debug output for solved angles
        std::cout << "Target " << i << " (deg): " 
                  << Sol.Theta0*180/M_PI << ", " 
                  << Sol.Theta1*180/M_PI << ", " 
                  << Sol.Theta2*180/M_PI << std::endl;
    }

    // Simulation Loop Setup
    ArmConfig StartConfig = TargetsRAD[0];
    ArmConfig EndConfig = TargetsRAD[1];
   
    // Define duration and time step
    double Duration = 0.5;  // seconds
    double dt = 0.001;      // seconds

    std::vector<Math::TrajectoryPoint> Path;

    // Initial Path
    Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Duration, dt);

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Check for IK failures (NaN)
    if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
        std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
        return -1;
    }

    // Run simulation loop
    double StartTime = glfwGetTime();
    int LoopSize = TargetsXYZ.size();
    int LoopCount = 1;                  // Start moving to index 1

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {       
            if (TimeElapsed > Duration + 0.1){    // + pause at end
                
                // Logic to cycle through targets
                LoopCount++;
                if (LoopCount >= LoopSize){
                    LoopCount = 0;
                }
              
                // connect start and end points to loop
                StartConfig = EndConfig;
                EndConfig = TargetsRAD[LoopCount];

                // reset clock
                StartTime = CurrentRealTime;
                TimeElapsed = 0.0;
                std::cout << "Moving to Target: " << LoopCount << std::endl;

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