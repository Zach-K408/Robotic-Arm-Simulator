#include <iostream>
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
    //Test.SetupLink(0, "Base.stl", 1.0f);
    // ID 1 (Link 1): Length 0.4 meters (Distance to Elbow)
    Test.SetupLink(1, "Base.stl", 1.0f);
    // ID 2 (Link 2): Length 0.3 meters (Distance to End Effector)
    Test.SetupLink(2, "Base.stl", 1.0f);

    //Setup Trajectory
    Math::TrajectoryGenerator Generator;
    ArmConfig Start = {{0.0, 0.0, 0.0}};
    ArmConfig End   = {{1.57, -2, 0.0}};

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(Start, End, 10.0, 0.005);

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