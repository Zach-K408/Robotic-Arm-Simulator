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

int main() {
    // Setup graphics and invese kinematics classes
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;
    InverseKinematics::JointAngles IK_Solver;

    // Configure Robot Dimensions
    IK_Solver.UI.L0 = 0.15; // Base Height Offset
    IK_Solver.UI.L1 = 1.0;  // Link 1 Length
    IK_Solver.UI.L2 = 1.0;  // Link 2 Length

    // Configure Renderer Links 
    Simulator.SetupLink(0, "Base.stl", IK_Solver.UI.L0);
    Simulator.SetupLink(1, "Link.stl", IK_Solver.UI.L1);
    Simulator.SetupLink(2, "Link.stl", IK_Solver.UI.L2);
    //-------------------------------
    //FOR TESTING WITH ANGLES IN DEG
    //-------------------------------
    
    std::vector<PoseTargetDeg> TargetsDEG = {
        { 0.0   , 10  , 20   },   // Start Position ([0], [1], [2]),
        { 90    , 75  , 20   },
        { 90    , 10  , 20   },
        { 180   , 75  , 20   },
        { 180   , 10  , 20   },
        { 270   , 75  , 20   },
        { 270   , 10  , 20   },
        { 360   , 75  , 20   },
        { 360   , 10  , 20   },
        { 270   , 75  , 20   },
        { 270   , 10  , 20   },
        { 180   , 75  , 20   },
        { 180   , 10  , 20   },
        { 90    , 75  , 20   },
        { 90    , 10  , 20   },
        { 0.0   , 75  , 20   } // End Position
    };
    std::vector<ArmConfig> TargetsRAD(TargetsDEG.size());;
    
    for (int i = 0; i < TargetsDEG.size(); i++){
        IK_Solver.S.Theta0 = TargetsDEG[i].a * M_PI/180; 
        IK_Solver.S.Theta1 = TargetsDEG[i].b * M_PI/180; 
        IK_Solver.S.Theta2 = TargetsDEG[i].c * M_PI/180;   
        TargetsRAD[i] = {{IK_Solver.S.Theta0, IK_Solver.S.Theta1, IK_Solver.S.Theta2}};
        std::cout << "From For main.cpp " << i << " (deg): " << IK_Solver.S.Theta0*180/M_PI << ", " << IK_Solver.S.Theta1*180/M_PI << ", " << IK_Solver.S.Theta2*180/M_PI << std::endl;
    }

    // initialize first and last config
    ArmConfig StartConfig;
    ArmConfig EndConfig = TargetsRAD[0]; 

    // Define duration and time step
    double Duration = 0.5;  // second
    double dt = 0.001;      // second
    
    std::vector<Math::TrajectoryPoint> Path;

    std::cout << "Path Generated. Duration: " << Duration << " seconds @ " << 1.0/dt << "Hz." << std::endl;
    
    // Check path for errors
    //if (std::isnan(StartConfig.JointAngles[0]) || std::isnan(EndConfig.JointAngles[0])) {
    //    std::cerr << "CRITICAL ERROR: IK Solver failed to find a valid START or END position." << std::endl;
    //    return -1;
    //}
    // Run simulation loop
    double StartTime = glfwGetTime();
    bool MovingForward = true;
    int LoopSize = TargetsDEG.size()-1;
    int LoopCount = 0;

    while (Simulator.IsOpen()) {
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {
            if (TimeElapsed > Duration + 0.01) {    // + pause at end
                if (LoopCount == LoopSize){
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