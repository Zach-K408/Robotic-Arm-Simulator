/**********************************************************************************
* File:         UnitTestsIK.cpp
* Purpose:      utomated unit tests for core project logic (Inverse Kinematics Math) 
                using the Google Test framework.
**********************************************************************************/

/*********************************** INCLUDES ********************************/
#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include "InverseKinematics.h"
#include "Model.h"

using namespace InverseKinematics;

//  ==========================================
//  TEST 1: INVERSE KINEMATICS 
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

//  Test Case 2: Checks IK solution for a fully stretched, reachable target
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

//  Test Case 3: Checks IK solution for a target straight above the shoulder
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