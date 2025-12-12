/******************************************************************************
* File:         Sim.cpp
* Purpose:      Implementation of the Simulation logic.
* Description:  Initializes Renderer, solves IK for the target in Model,
*               generates trajectory, and renders the result.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <cmath> 
#include <thread>
#include <chrono>
#include "Sim.h"
#include "Renderer.h"
#include "Model.h"
#include "InverseKinematics.h"
#include "Utils.h"
#include "Trajectory.h"

using namespace Mech524;
using namespace InverseKinematics;

/********************************** MAIN *************************************/

void RunSimulation(Model& model) {

    // Initialize Graphics and Kinematics Modules
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) {
        std::cerr << "Error: Failed to initialize Renderer." << std::endl;
        return;
    }
    Math::TrajectoryGenerator Generator;

    // Initialize Solver
    JointAngles IK_Solver(model);
    
    // Get Parameters Accessor
    auto& Params = model.GetParameters();

    // Configure Renderer Links (Map geometry to Links)
    Simulator.SetupLink(0, "Base.stl", Params.L0);
    Simulator.SetupLink(1, "Link.stl", Params.L1);
    Simulator.SetupLink(2, "Link.stl", Params.L2);

    // Define Waypoints in Cartesian Targets, (x, y, z)
    std::vector<PoseTargetXYZ> TargetsXYZ;

    // Add Start Position (From Model Xs, Ys, Zs)
    TargetsXYZ.push_back({Params.Xs, Params.Ys, Params.Zs});

    // Add End Position (From Model Xe, Ye, Ze)
    TargetsXYZ.push_back({Params.Xe, Params.Ye, Params.Ze});
    
    std::vector<ArmConfig> TargetsRAD(TargetsXYZ.size());
    
    // Solve Inverse Kinematic
    for (int i = 0; i < TargetsXYZ.size(); i++){
        // Update Model Parameters
        Params.Xe = TargetsXYZ[i].x; 
        Params.Ye = TargetsXYZ[i].y; 
        Params.Ze = TargetsXYZ[i].z;   
        
        // Execute Solver
        IK_Solver.Execute();
        
        // Get Solution
        auto& Sol = model.GetSolution();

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
   
    // Define time step
    double dt = 0.001;      // seconds

    // Initial Path
    std::vector<Math::TrajectoryPoint> Path;    
    Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Params.SimTime, dt);

    std::cout << "Path Generated. Duration: " << Params.SimTime << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Check for IK failures (NaN)
    if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
        std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
        return;
    }

    // Run simulation
    double StartTime = glfwGetTime();
    int LoopSize = TargetsXYZ.size();
    int LoopCount = 1;                  // Start moving to index 1
    bool IsPaused = false;

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Params.SimTime) {       
            if (TimeElapsed > Params.SimTime + 0.1){    // + pause at end
                
                // Logic to cycle through targets
                LoopCount++;
                
                // Pause if final position is reached
                if (LoopCount >= LoopSize){
                    IsPaused = true;
                    std::cout << "Simulation Finished. Closing Simulation in 3 seconds." << std::endl;
                    std::this_thread::sleep_for(std::chrono::seconds(3));
                    return;
                } else {
                    // connect start and end points to loop
                    StartConfig = EndConfig;
                    EndConfig = TargetsRAD[LoopCount];

                    // reset clock
                    StartTime = CurrentRealTime;
                    TimeElapsed = 0.0;
                    std::cout << "Moving to Target: " << LoopCount << std::endl;

                    // generate new path
                    Path = Generator.GenerateTrajectory(StartConfig, EndConfig, Params.SimTime, dt);
                }
            }   
        }

        ArmConfig CurrentPose;

        // freeeze and keep rendering the final position
        if (IsPaused) {
            CurrentPose = EndConfig; 
        }else {
            // Get Pose using time-based indexing
            int TargetIndex = (int)(TimeElapsed / dt);
            if (TargetIndex < Path.size()) {
                CurrentPose = Path[TargetIndex].Position;
            } else {
                CurrentPose = EndConfig; 
            }
            
        }
        
        Simulator.Render(CurrentPose);
    }
}