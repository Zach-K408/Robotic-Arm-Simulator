#include <gtest/gtest.h>
#include "../header/inverse_kinematics.h"

// verify if DistanceXYZ is L1^2 + L2^2 using gtest
TEST(Workspace, VerifyDistance) {
    Model TestModel;
    InverseKinematics::Workspace W(TestModel); 
    W.Distance();

    // Distance XYZ and XZ -> sqrt(2^2 + 2^2) = 2.
    ASSERT_NEAR(W.GetDistance(), sqrt(8), 1e-4);
}

// verify if theta1 is between 0 and 180 degrees

