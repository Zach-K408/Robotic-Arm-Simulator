/**********************************************************************************
* File:         UnitTestsTrajGen.cpp
* Purpose:      Automated unit tests for core project logic (Trajectory Generation ) 
                using the Google Test framework.
**********************************************************************************/

/*********************************** INCLUDES ********************************/
#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "Trajectory.h"
#include "Model.h"

using namespace Mech524;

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

/********************************** MAIN *************************************/
// Entry point for GTest
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}