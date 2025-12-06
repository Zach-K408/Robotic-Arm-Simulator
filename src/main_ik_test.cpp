#define _USE_MATH_DEFINES
#include <iostream>
#include <vector>
#include <cmath> 
#include "Renderer.h"
#include "Model.h" 
#include "InverseKinematics.h"
#include "Utils.h"
#include "Trajectory.h"

// Use both namespaces so compiler finds 'Model', 'JointAngles', and 'ElbowConfiguration'
using namespace Mech524;
using namespace InverseKinematics; 

int main() {
    Graphics::Renderer Simulator;
    if (!Simulator.Init()) return -1;
    Math::TrajectoryGenerator Generator;

    // 1. Create the Model
    Model RobotModel;

    // 2. Initialize the IK Solver passing the Model by reference
    JointAngles IK_Solver(RobotModel);

    // 3. Get reference to Parameters so we can set them
    // (Based on your header: model.GetParameters())
    auto& Params = RobotModel.GetParameters();

    // Configure Robot Dimensions via the Parameters reference
    Params.L0 = 0.15; 
    Params.L1 = 1.0;  
    Params.L2 = 1.0;  
    
    // Set Elbow Configuration (Required for Compute)
    Params.Position = ElbowConfiguration::Up;

    std::vector<PoseTargetXYZ> TargetsXYZ = {
        { 0.0, 2.15, 0.0 }, 
        { 2.0, 0.15, 0.0 }  
    };

    std::vector<ArmConfig> TargetsRAD(TargetsXYZ.size());

    for (int i = 0; i < TargetsXYZ.size(); i++){
        std::cout << "Target " << i << "(x, y, z): " << TargetsXYZ[i].x << ", " << TargetsXYZ[i].y << ", " << TargetsXYZ[i].z << std::endl;
        
        // 4. Update the Model Parameters
        Params.Xe = TargetsXYZ[i].x; 
        Params.Ye = TargetsXYZ[i].y; 
        Params.Ze = TargetsXYZ[i].z;   
        
        // 5. Call Execute on the SOLVER, not the Model
        IK_Solver.Execute();

        // 6. Retrieve data from the MODEL, not the Solver
        // (IK_Solver.S is private, so we get the solution from the Model directly)
        auto& Sol = RobotModel.GetSolution();

        TargetsRAD[i] = {{Sol.Theta0, Sol.Theta1, Sol.Theta2}};
        
        std::cout << "Result " << i << " (deg): " 
                << Sol.Theta0 * 180.0 / M_PI << ", " 
                << Sol.Theta1 * 180.0 / M_PI << ", " 
                << Sol.Theta2 * 180.0 / M_PI << std::endl;
    }

    return 0;
}