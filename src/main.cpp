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

    //Setup Trajectory
    Math::TrajectoryGenerator Generator;
    ArmConfig Start = {{0.0, 0.0, 0.0}};
    ArmConfig End   = {{6.28, 6.28, 0.0}};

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