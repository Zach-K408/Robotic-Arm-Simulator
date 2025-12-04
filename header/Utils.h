
/******************************************************************************
* File: Utils.h
* Purpose: Common utility structures and constants.
* Description: Defines the number of joints and the standard configuration 
* struct used across the simulation and solver.
******************************************************************************/

#pragma once

/*********************************** INCLUDES ********************************/
#include <vector>

/*********************************** DEFINES *********************************/
#define NumJoints 3 // The number of angles (Base, Shoulder, Elbow)

/******************************* OBJECT DEFINITIONS **************************/

namespace Mech524 {

    // Represents the state of the robot arm
    struct ArmConfig {
        // Target position of joint angles
        double JointAngles[NumJoints];
    };    

    // Target position in terms of Cartesian coordinates
    struct PoseTargetXYZ {
        double x, y, z; 
    };

    //  Target position in terms of joint angles
    struct PoseTargetDeg { 
        double a, b, c; 
    };

} // namespace Mech524