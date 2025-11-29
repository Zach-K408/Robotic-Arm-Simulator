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

// Fine the motion in cartesian coordinates
    struct PoseTargetXYZ { double x, y, z; };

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

    std::vector<PoseTargetXYZ> TargetsXYZ = {
        { 0.0, 2.15, 0.0 }, // Start Position (x, y, z)  y is UP
        //{ 2.0, 0.15, 0.0 }  // End Position
    };

    std::vector<ArmConfig> TargetsRAD(TargetsXYZ.size());;

    IK_Solver.UI.Position = ElbowConfiguration::Up;

    for (int i = 0; i < TargetsXYZ.size(); i++){
        std::cout << "from For main.cpp " << i << "(x, y, z): " << TargetsXYZ[0].x << ", " << TargetsXYZ[0].y << ", " << TargetsXYZ[0].z << std::endl;
        IK_Solver.UI.Xe = TargetsXYZ[i].x; 
        IK_Solver.UI.Ye = TargetsXYZ[i].y; 
        IK_Solver.UI.Ze = TargetsXYZ[i].z;   
        IK_Solver.Compute();
        TargetsRAD[i] = {{IK_Solver.S.Theta0, IK_Solver.S.Theta1, IK_Solver.S.Theta2}};
        std::cout << "From For main.cpp " << i << " (deg): " 
                << IK_Solver.S.Theta0*180/M_PI << ", " 
                << IK_Solver.S.Theta1*180/M_PI << ", " 
                << IK_Solver.S.Theta2*180/M_PI << std::endl;
    }

}