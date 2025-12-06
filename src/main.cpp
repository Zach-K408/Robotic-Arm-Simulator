/******************************************************************************
* File: main.cpp
* Purpose: Executes inverse_kinematics to compute the joint angles of a planar
* RR mechanism given an end-effector position and update the model.
* Description: Creates model instance, computes joint angles, then stores in
* model.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "../header/model.h"
#include "../header/inverse_kinematics.h"

/********************************* FUNCTION DEFINITIONS **********************/
int main() {
    Model model;
    InverseKinematics::JointAngles j(model);
    j.Execute();
    return 0;
}