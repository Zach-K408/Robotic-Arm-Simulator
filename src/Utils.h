// src/Utils.h
#pragma once
#include <vector>
#define NumJoints 3 // The number of angles
namespace Mech524 {

struct ArmConfig {
    double JointAngles[NumJoints]; 
};

struct Pose {
    double x, y, z;
    double roll, pitch, yaw;
};

} // namespace Mech524