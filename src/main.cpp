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
    if(!Test.Init()){ return -1; }

    // Setup Robot Links
    Test.SetupLink(0, "Base.stl", 0.15f);
    Test.SetupLink(1, "Link.stl", 1.0f);
    Test.SetupLink(2, "Link.stl", 1.0f);

    //Setup Trajectory
    Math::TrajectoryGenerator Generator;
    ArmConfig Start = {{0.0, 0.0, 0.0}};              // Joint Angles in Rad  {Joint 1, Joint 2, Joint 3}
    ArmConfig End   = {{3*6.28, 1.57, -1.57}};        //

    double Duration = 10.0;      // seconds
    double dt = 0.005;           // seconds

    std::vector<Math::TrajectoryPoint> Path = Generator.GenerateTrajectory(Start, End, Duration, dt);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Time\t| Position 0\t| Position 1\t| Position 2\t| Velocity 0\t| Velocity 1\t| Velocity 2\t| Accel. 0\t| Accel. 1\t| Accel. 2\t|" << std::endl;
    std::cout << "-------------------------------------------------------------------------------------------------------------------------------" << std::endl;

    for (const auto& pt : Path){
        std::cout << pt.Time << "\t| "
                << pt.Position.JointAngles[0] << "\t| "
                << pt.Position.JointAngles[1] << "\t| "
                << pt.Position.JointAngles[2] << "\t| "
                << pt.Velocity.JointAngles[0] << "\t| "
                << pt.Velocity.JointAngles[1] << "\t| "
                << pt.Velocity.JointAngles[2] << "\t| "
                << pt.Acceleration.JointAngles[0] << "\t|"
                << pt.Acceleration.JointAngles[1] << "\t| "
                << pt.Acceleration.JointAngles[2] << "\t| " << std::endl;
    }

    std::cout << "-------------------------------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << "Test Complete. Generated " << Path.size() << " points." << std::endl;

    int FrameIndex = 0;
    // Time tracking setup for controlled speed
    double StartTime = glfwGetTime();

    // Simulation Loop
    while (Test.IsOpen()) {
        
        // Calculate how much Real Time has passed
        double CurrentRealTime = glfwGetTime();
        double TimeElapsed = CurrentRealTime - StartTime;

        // Loop the animation
        if (TimeElapsed > Duration) {
            StartTime = CurrentRealTime; // Reset clock
            TimeElapsed = 0.0;
        }

        // Calculate which index corresponds to this time
        // Formula: Index = Time / dt
        int TargetIndex = (int)(TimeElapsed / dt);

        // Get the current pose from our pre-calculated path
        ArmConfig CurrentPose;
        if (TargetIndex < Path.size()) {
            CurrentPose = Path[TargetIndex].Position;
        } else {
            CurrentPose = End; // Stay at the end
        }

        // Render the robot at this specific pose
        Test.Render(CurrentPose);
    }
    return 0;
}