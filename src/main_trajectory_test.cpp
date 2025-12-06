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

int main() {
    // Setup graphics and invese kinematics classes
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;

    // 1. Create Model
    Model RobotModel;
    // 2. Initialize Solver with Model
    JointAngles IK_Solver(RobotModel);
    
    // 3. Get Parameters reference
    auto& Params = RobotModel.GetParameters();

    // Configure Robot Dimensions
    Params.L0 = 0.15; // Base Height Offset
    Params.L1 = 1.0;  // Link 1 Length
    Params.L2 = 1.0;  // Link 2 Length

    // Configure Renderer Links 
    Simulator.SetupLink(0, "Base.stl", Params.L0);
    Simulator.SetupLink(1, "Link.stl", Params.L1);
    Simulator.SetupLink(2, "Link.stl", Params.L2);

    //-------------------------------
    // FOR TESTING WITH ANGLES IN DEG
    //-------------------------------
    
    std::vector<PoseTargetDeg> TargetsDEG = {
        { 0.0   , 10   , 20   },   // Start Position ([0], [1], [2]),
        { 90    , 75   , 20   },
        { 90    , 10   , 20   },
        { 180   , 75   , 20   },
        { 180   , 10   , 20   },
        { 270   , 75   , 20   },
        { 270   , 10   , 20   },
        { 360   , 75   , 20   },
        { 360   , 10   , 20   },
        { 270   , 75   , 20   },
        { 270   , 10   , 20   },
        { 180   , 75   , 20   },
        { 180   , 10   , 20   },
        { 90    , 75   , 20   },
        { 90    , 10   , 20   },
        { 0.0   , 75   , 20   } // End Position
    };
    
    std::vector<ArmConfig> TargetsRAD(TargetsDEG.size());;
    
    // Convert DEG to RAD directly (No IK needed since we have joint angles)
    for (int i = 0; i < TargetsDEG.size(); i++){
        double t0 = TargetsDEG[i].a * M_PI/180; 
        double t1 = TargetsDEG[i].b * M_PI/180; 
        double t2 = TargetsDEG[i].c * M_PI/180;   
        TargetsRAD[i] = {{t0, t1, t2}};
        std::cout << "Target " << i << " (deg): " << TargetsDEG[i].a << ", " << TargetsDEG[i].b << ", " << TargetsDEG[i].c << std::endl;
    }

    // initialize first and last config
    ArmConfig StartConfig;
    ArmConfig EndConfig = TargetsRAD[0]; 

    // Define duration and time step
    double Duration = 0.5;  // second
    double dt = 0.001;      // second
    
    std::vector<Math::TrajectoryPoint> Path;

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Run simulation loop
    double StartTime = glfwGetTime();
    int LoopSize = TargetsDEG.size();
    int LoopCount = 0;

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {
            if (TimeElapsed > Duration + 0.01) {    // + pause at end
                
                // Logic to cycle through targets
                if (LoopCount >= LoopSize - 1){
                    LoopCount = 0;
                } else {
                    LoopCount++;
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