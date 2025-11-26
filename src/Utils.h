// src/Utils.h
#pragma once
#include <vector>

namespace Mech524 {

struct ArmConfig {
    double JointAngles[6]; // The 3 angles
};

struct Pose {
    double x, y, z;
    double roll, pitch, yaw;
};

} // namespace Mech524