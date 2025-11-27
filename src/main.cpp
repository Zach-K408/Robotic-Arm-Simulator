#include <iostream>
#include <iomanip>
#include <vector>
#include "Graphics/Renderer.h"
#include "Math/Trajectory.h"
#include "Utils.h"

using namespace Mech524;

int main(){
    // Create test renderer
    Graphics::Renderer Test;

    // Initialize
    if(!Test.Init()){
        return -1;
    }
    // ID 0 (Base): Length doesn't matter (0.0)
    Test.SetupLink(0, "Base.stl", 0.15f);
    // ID 1 (Link 1): Length 1 meters (Distance to Elbow)
    Test.SetupLink(1, "Link.stl", 1.0f);
    // ID 2 (Link 2): Length 1 meters (Distance to End Effector)
    Test.SetupLink(2, "Link.stl", 1.0f);

    //Setup Trajectory
    Math::TrajectoryGenerator Generator;
    ArmConfig Start = {{0.0, 0.0, 0.0}};              // Joint Angles in Rad  {Joint 1, Joint 2, Joint 3}
    ArmConfig End   = {{3*6.28, 1.57, -1.57}};        //
    
    double Duration = 10.0;      // seconds
    double dt = 0.005;           // seconds

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(Start, End, Duration, dt);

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

    int FrameIndex = 0;

    // Simulation Loop
    while (Test.IsOpen()) {
        
        // Get the current pose from our pre-calculated path
        ArmConfig CurrentPose;
        
        if (FrameIndex < Path.size()) {
            CurrentPose = Path[FrameIndex].Position;
            FrameIndex++; // Move to next frame
        } else {
            CurrentPose = End; // Stay at the end
        }

        // Render the robot at this specific pose
        Test.Render(CurrentPose);
    }
    return 0;
}