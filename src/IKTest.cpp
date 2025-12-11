#include "../header/InverseKinematics.h"
#include <gtest/gtest.h>

class WorkspaceTest : public ::testing::Test {
  protected:
    Model TestModel;
    Parameters TestP;
    WorkspaceConstraints TestWC;

    void SetUp() {
    
    // Initialize testing parameters
    TestP.Xe = 2;
    TestP.Ze = 2;
    TestP.Ye = 1;
    TestP.L1 = 3;
    TestP.L2 = 2;
    TestP.Position = ElbowConfiguration::Up;
    TestModel.SetParameters(TestP);

    // Initialize workspace constraints
    TestWC = TestModel.GetConstraints();
  }
};

// Confirm that the Distance method computes the correct distances to end-effector 
TEST_F(WorkspaceTest, Distances) {
  InverseKinematics::Workspace W(TestModel);
  W.Distance();

  // Distance XZ -> sqrt(2^2 + 2^2).
  EXPECT_NEAR(W.GetDistanceXZ(), sqrt(8), 1e-4);

  // Distance XYZ -> sqrt(2^2 + 2^2 + 1^2) = 3.
  EXPECT_NEAR(W.GetDistanceXYZ(), 3, 1e-4);
}

// Confirm that L1 > L2 (or L2 can collide with base)
TEST_F(WorkspaceTest, LinkLengths) {

  EXPECT_GT(TestP.L1, TestP.L2);
}

// Confirm outer radius and inner radius
TEST_F(WorkspaceTest, RadialBoundaries) {

  EXPECT_EQ(TestWC.OuterRadius, 5);
  EXPECT_EQ(TestWC.InnerRadius, 1);
}

// Confirm that solution is valid for a given test case.
// Check that Execute method returns correct solution.
// Compared against analytical values
TEST_F(WorkspaceTest, Solution) {
    
    // Run IK solver
    InverseKinematics::JointAngles JTest(TestModel);
    JTest.Execute();
    
    // Theta0 should be 45 degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta0, 0.7854, 1E-4);

    // Theta1 should be 58.4 degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta1, 1.0195, 1E-4);

    // Theta2 should be x degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta2, -1.9106, 1E-4);
}


