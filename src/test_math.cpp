#include <iostream>
#include <iomanip>
#include "Math/Trajectory.h"
#include "Utils.h"

using namespace Mech524;

int main(){
    std::cout << "=== Starting Trajectory Test ===" << std::endl;
    
    // Instantiate generator
    Math::TrajectoryGenerator Generator;

    // Define start and end config
    ArmConfig StartConfig;
    ArmConfig EndConfig;

    //Initializing all joint to 0
    for (int i = 0; i < NumJoints; ++i){
        StartConfig.JointAngles[i] = 0;
        EndConfig.JointAngles[i] = 0;  
    }

    // Define a move for testing:
    EndConfig.JointAngles[0] = 1.0;
    EndConfig.JointAngles[1] = 0.5;

    double Duration = 3.0;
    double dt = 0.5;

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(
        StartConfig, EndConfig, Duration, dt
    );

    //print test results
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Time\t| Position\t| Velocity\t| Acceleration\t|" << std::endl;
    std::cout << "-------------------------------------" << std::endl;

    for (const auto& pt : Path){
        std::cout << pt.Time << "\t| "
                << pt.Position.JointAngles[0] << "\t| "
                << pt.Velocity.JointAngles[0] << "\t| "
                << pt.Acceleration.JointAngles[0] << "\t|" << std::endl;
    }

    std::cout << "-------------------------------------" << std::endl;
    std::cout << "Test Complete. Generated " << Path.size() << " points." << std::endl;

    return 0;
}