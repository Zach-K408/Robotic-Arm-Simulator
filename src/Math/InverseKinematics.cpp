/******************************************************************************
* File: InverseKinematics.cpp
* Purpose: Compute the joint angles of a planar RR mechanism given an
* end-effector position.
* Description: Verifies that the given end-effector position is reachable 
* within the defined workspace, 
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include <iostream>
#include <cmath>
#include "DataModel.h"
#include "InverseKinematics.h"
#define _USE_MATH_DEFINES

#define NULL __null

/******************************* OBJECT DEFINITIONS **************************/

namespace InverseKinematics {
  
  JointAngles::JointAngles(){}
  Workspace::Workspace(){}

  /*===========================================================================
  * Method: Stores length of position vector from the shoulder to the 
  * end-effector.
  * Arguments: None.
  * Returns: None. 
  */
  void Workspace::PositionLength() {
    // calculate horizontal distance (r)
    double r = sqrt(pow(UI.Xe, 2) + pow(UI.Ze, 2));
    
    // calculate vertical distance relative to shoulder (Y')
    double Y_rel = UI.Ye - UI.L0;

    // total distance from shoulder joint
    EndEffector = sqrt(pow(r, 2) + pow(Y_rel, 2));
  }

  /*===========================================================================
  * Method: Checks if end-effector position is within workspace.
  * Arguments: None.
  * Returns: 0 if reachable, otherwise 1 (Bool). 
  */
  bool Workspace::Validate() {
    if (EndEffector > WC.OuterRadius) {
      // Selected position is too far and outside workspace.
      IsReachable = false;
    }

    if (EndEffector < WC.InnerRadius) {
      // Selected position is too close and outside workspace.
      IsReachable = false;
    }
    return IsReachable;
  }
  
  /*===========================================================================
  * Method: Checks if Theta1 is within range of workspace.
  * Arguments: Joint angles (Struct).
  * Returns: 0 if valid, otherwise 1 (Bool). 
  */
  bool JointAngles::IsValid(const Solution &S) {
    return !std::isnan(S.Theta1) && !std::isnan(S.Theta2);
  }
  
  /*===========================================================================
  * Method: Computes joint angles Theta1 and Theta2.
  * Arguments: Elbow configuration (Enum).
  * Returns: Theta1 and Theta2 (Struct). 
  */
  void JointAngles::Compute() {
    // used for debuging the coordinates input to Compute()
    // std::cout << "from IK.cpp (X, Z, Y): " << UI.Xe << ", " << UI.Ye << ", " << UI.Ze << std::endl;

    // calculate Base Angle (Theta 0)
    // if X and Z are both 0, keep base angle 0 (or previous angle)
    if (std::abs(UI.Xe) < 1e-9 && std::abs(UI.Ze) < 1e-9) {
        S.Theta0 = 0.0;
    } else {
        S.Theta0 = atan2(UI.Ze, UI.Xe);
    }

    // calculate planar distance (r) and height (Y)
    double r = sqrt(pow(UI.Xe, 2) + pow(UI.Ze, 2));
    // vertical height relative to Shoulder
    double Y = UI.Ye - UI.L0;
    
    // Update Workspace Constraints
    WC.Update(UI);
    
    // Check if target is out of reach
    double dist = sqrt(pow(r, 2) + pow(Y, 2));
      if (dist > WC.OuterRadius || dist < WC.InnerRadius) {
          std::cerr << "IK ERROR: Target Unreachable (Outside Workspace)" << std::endl;
          S = {S.Theta0, NAN, NAN}; // Return partial result
          return;
      }
    // calcuate cos(Theta2), Law of cosines
    double c2 = (pow(r, 2) + pow(Y, 2) - pow(UI.L1, 2) - pow(UI.L2, 2)) /
                (2 * UI.L1 * UI.L2);
    
    // Clamp c2 to [-1, 1] to prevent math errors from floating point noise
    if (c2 > 1.0) c2 = 1.0;
    if (c2 < -1.0) c2 = -1.0;

    // calcuate sin(Theta2), based on configuration (Up or Down)
    double s2 = sqrt(1.0 - pow(c2, 2));
    if (UI.Position == ElbowConfiguration::Up) {
      s2 = -s2; // Invert Elbow configuration
    }
    
    // calculate Theta2
    S.Theta2 = atan2(s2, c2);
    
    // calculate coefficients to solve for Theta1
    double K1 = UI.L1 + UI.L2 * c2;
    double K2 = UI.L2 * s2;
    
    // calculate Theta1
    S.Theta1 = atan2(Y, r) - atan2(K2, K1) - (M_PI / 2.0);
    
    /*
    std::cout << ElbowUp.Theta0 << ", " << ElbowUp.Theta1 << ", " << ElbowUp.Theta2 << std::endl;
    std::cout << ElbowDown.Theta0 << ", " << ElbowDown.Theta1 << ", " << ElbowDown.Theta2 << std::endl;
    std::cout << "from IK.cpp (deg): " << S.Theta0*180/M_PI << ", " << S.Theta1*180/M_PI << ", " << S.Theta2*180/M_PI << std::endl;
    */
  }
};