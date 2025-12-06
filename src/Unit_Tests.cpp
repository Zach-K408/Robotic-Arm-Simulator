/**********************************************************************************
* File:        UnitTests.cpp
* Purpose:     Automated unit tests for core project logic (Trajectory Generation 
*              and Inverse Kinematics Math) using the Google Test framework.
**********************************************************************************/

/*********************************** INCLUDES ********************************/
#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "Trajectory.h"
#include "InverseKinematics.h"
#include "Model.h"

using namespace Mech524;
using namespace InverseKinematics;

//  ==========================================
//  TEST 1: TRAJECTORY GENERATOR
//  Test common data for trajectory tests
//  ==========================================
class TrajectoryTest : public ::testing::Test {
protected:
    Math::TrajectoryGenerator Generator;
    double Duration = 1.0;
    double dt = 0.1;
};

//  Test Case 1: Verifies the path contains the correct number of points
TEST_F(TrajectoryTest, GeneratesCorrectNumberOfPoints) {
    ArmConfig Start = {{0, 0, 0}};
    ArmConfig End   = {{1, 1, 1}};

    // Generate path
    auto Path = Generator.GenerateTrajectory(Start, End, Duration, dt);

    // Expected points ≈ Duration / dt. (1.0 / 0.1 = 10 points)
    // We check if it's reasonably close (>= 10)
    ASSERT_GT(Path.size(), 0);
    EXPECT_GE(Path.size(), 10);
}

//  Test Case 2: Verifies the path starts and ends at the commanded positions
TEST_F(TrajectoryTest, StartAndEndContinuity) {
    ArmConfig Start = {{0.5, 0.5, 0.5}};
    ArmConfig End   = {{1.0, 1.0, 1.0}};

    auto Path = Generator.GenerateTrajectory(Start, End, Duration, dt);

    // Check if the first point matches Start
    EXPECT_NEAR(Path.front().Position.JointAngles[0], Start.JointAngles[0], 1e-4);
    
    // Check if the last point matches End
    EXPECT_NEAR(Path.back().Position.JointAngles[0], End.JointAngles[0], 1e-4);
}

//  ==========================================
//  TEST 2: INVERSE KINEMATICS 
//  Test Base class to set up the robot model and solver
//  ==========================================
class IKTest : public ::testing::Test {
protected:
    Model RobotModel;

    // We use a pointer so we can initialize it in SetUp()
    JointAngles* Solver; 

    void SetUp() override {
        Solver = new JointAngles(RobotModel);
        
        // Configure a simple arm: Length 1 + Length 1 = Total Reach 2
        auto& P = RobotModel.GetParameters();
        P.L1 = 1.0;
        P.L2 = 1.0;
        P.L0 = 0.0; 
        P.Position = ElbowConfiguration::Up;
    }
    // TearDown runs after each test
    void TearDown() override {
        delete Solver;  // Cleans up memory
    }
};

//  Test Case 3: Checks IK solution for a fully stretched, reachable target
TEST_F(IKTest, SolvesKnownPosition_FullStretch) {
    auto& P = RobotModel.GetParameters();
    
    // Target: X=2, Y=0, Z=0 (Fully stretched to the right)
    P.Xe = 2.0; 
    P.Ye = 0.0; 
    P.Ze = 0.0;

    // Run Solver
    Solver->Execute();
    auto& Sol = RobotModel.GetSolution();

    // EXPECTED: If arm is length 2 and target is at distance 2, 
    // Angles Theta1 (Shoulder) and Theta2 (Elbow) should be 0.
    EXPECT_NEAR(Sol.Theta1, 0.0, 0.01);
    EXPECT_NEAR(Sol.Theta2, 0.0, 0.01);
}

//  Test Case 4: Checks IK solution for a target straight above the shoulder
TEST_F(IKTest, SolvesKnownPosition_90Degree) {
    auto& P = RobotModel.GetParameters();
    
    // Target: X=0, Y=2, Z=0 (Pointing straight UP)
    // Note: Y is the vertical axis in the Model logic
    P.Xe = 0.0; 
    P.Ye = 2.0; 
    P.Ze = 0.0;

    Solver->Execute();
    auto& Sol = RobotModel.GetSolution();

    // EXPECTED: Shoulder should be 90 degrees (PI/2), Elbow 0
    EXPECT_NEAR(Sol.Theta1, M_PI / 2.0, 0.01); 
}

/********************************** MAIN *************************************/
// Entry point for GTest
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}