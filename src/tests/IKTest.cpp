/******************************************************************************
* File: IKTest.cpp
* Purpose: To conduct logical tests on class methods within the 
* InverseKinematics namespace and to ensure expected behaviour.
* Description: The test fixture (IKTest) intializes a new model instance for 
* testing. Each unit test inherits from this fixture and uses GoogleTest 
* assertions to validate that the workspace and joint angle class methods 
* behave consistently with expectations.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "InverseKinematics.h"
#include <gtest/gtest.h>

/******************************* CLASS DEFINITIONS ***************************/
class IKTest : public ::testing::Test {
  protected:
    Model TestModel;
    Parameters TestP;
    WorkspaceConstraints TestWC;
    InverseKinematics::JointAngles TestJ;
    InverseKinematics::Workspace TestW;
    double LinkClearance = 0.1;

    /*=========================================================================
    * Constructor: Default constructor that initializes the Workspace and 
    * JointAngles objects with the testing model. Note: TestJ, and 
    * TestW are binded to the TestModel instance, so changes to the TestModel
    * are automatically reflected.
    * Arguments: None.
    * Returns: None.
    */
    IKTest() : TestW(TestModel), TestJ(TestModel) {};

    /*=========================================================================
    * Method: Initializes a new model instance for testing. GoogleTest 
    * automatically runs this method before each test case associated with this
    * fixture.
    * Arguments: None.
    * Returns: None.
    */
    void SetUp() {
    
    // Update the testing parameters.
    TestP.Xe = 2;
    TestP.Ze = 2;
    TestP.Ye = 1;
    TestP.L1 = 3;
    TestP.L2 = 2;
    TestP.Position = ElbowConfiguration::Up;
    TestModel.SetParameters(TestP);

    // Update the workspace constraints.
    TestModel.UpdateConstraints();
    
    // Update the distances to the end-effector.
    TestW.Distance();

    // Update the model solution
    TestJ.Execute();
    }
};

/********************************** UNIT TESTS *******************************/

/*=============================================================================
* Test Name: Distances.
* Fixture: IKTest.
* Purpose: Verifies that the Workspace::Distance() method computes the 
* correct distances to the end-effector in XZ plane and XYZ space. 
*/
TEST_F(IKTest, Distances) {

  // Distance XZ -> sqrt(2^2 + 2^2).
  EXPECT_NEAR(TestW.GetDistanceXZ(), sqrt(8), 1e-4);

  // Distance XYZ -> sqrt(2^2 + 2^2 + 1^2).
  EXPECT_NEAR(TestW.GetDistanceXYZ(), 3, 1e-4);
}

/*=============================================================================
* Test Name: LinkLengths.
* Fixture: IKTest.
* Purpose: Verifies that link 1 is longer than link 2 to ensure that link 2
* can't collide with the base.
*/
TEST_F(IKTest, LinkLengths) {
  EXPECT_GT(TestP.L1, TestP.L2 + LinkClearance);
}

/*=============================================================================
* Test Name: RadialBoundaries.
* Fixture: IKTest.
* Purpose: Verifies that the WorkspaceConstraints() constructor contains the
* correct outer and inner radial boundaries.
*/
TEST_F(IKTest, RadialBoundaries) {
  TestWC = TestModel.GetConstraints();
  EXPECT_EQ(TestWC.OuterRadius, 5);
  EXPECT_EQ(TestWC.InnerRadius, 1);
}

/*=============================================================================
* Test Name: Reachable.
* Fixture: IKTest.
* Purpose: Verifies that the Workspace::Validate() method returns the 
* correct boolean value for IsReachable.
*/
TEST_F(IKTest, Reachable) {
  EXPECT_EQ(TestW.Validate(), true);
}

/*=============================================================================
* Test Name: Solution.
* Fixture: IKTest.
* Purpose: Verifies that JointAngles::Execute() computes and stores the
* correct joint angle solution for the given elbow configuration. Compares
* the result against known values.
*/
TEST_F(IKTest, Solution) {
    
    // Theta0 should be 45 degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta0, 0.7854, 1E-4);

    // Theta1 should be ~58.4 degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta1, 1.0195, 1E-4);

    // Theta2 should be ~-109.5 degrees
    EXPECT_NEAR(TestModel.GetSolution().Theta2, -1.9106, 1E-4);
}

/*=============================================================================
* Test Name: AngleConstraint.
* Fixture: IKTest.
* Purpose: Verifies that the JointAngles::IsValid() method returns the
* correct boolean value for the computed joint angle solution. Note: Link1 
* (Theta1) is constrained to 0 to 180 degrees of rotation because it is 
* assumed that the base of the robotic arm is mounted on a flat table.
*/
TEST_F(IKTest, AngleConstraint) {
    EXPECT_EQ(TestJ.IsValid(TestModel.GetSolution()), true);
}