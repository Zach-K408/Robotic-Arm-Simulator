/******************************************************************************
* File: inverse_kinematics.cpp
* Purpose: Compute the joint angles of a planar RR mechanism given an
* end-effector position.
* Description: Verifies that the given end-effector position is reachable 
* within the defined workspace, 
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include <iostream>
#include <cmath>
#include "data_model.h"
#include "inverse_kinematics.h"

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
    double r = sqrt(pow(UI.Xe, 2) + pow(UI.Ye, 2));
    
    // calculate vertical distance relative to shoulder (z')
    double z_rel = UI.Ze - UI.L0;

    // yotal distance from shoulder joint
    EndEffector = sqrt(pow(r, 2) + pow(z_rel, 2));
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
  bool JointAngles::IsValid(Solution &S) {
    if (S.Theta1 < WC.MinTheta1 || S.Theta1 > WC.MaxTheta1) {
      return false;
    }
    return true;
  }
  
  /*===========================================================================
  * Method: Computes joint angles Theta1 and Theta2.
  * Arguments: Elbow configuration (Enum).
  * Returns: Theta1 and Theta2 (Struct). 
  */
  Solution JointAngles::Compute(enum ElbowConfiguration Position) {
    Solution S;
    
    // calculate Base Angle (Theta 0)
    S.Theta0 = atan2(UI.Ye, UI.Xe);

    // calculate planar distance (r) and height (z)
    double r = sqrt(pow(UI.Xe, 2) + pow(UI.Ye, 2));
    // vertical height relative to Shoulder
    double z = UI.Ze - UI.L0;

    // calcuate cos(Theta2)
    double c2 = (pow(r, 2) + pow(z, 2) - pow(UI.L1, 2) - pow(UI.L2, 2)) /
                (2 * UI.L1 * UI.L2);
    
    if (c2 < -1 || c2 > 1) {
      // position is unreachable. Throw an error 
    }

    // calcuate sin(Theta2) 
    double s2 = sqrt((1 - pow(c2, 2)));
    
    if (Position == ElbowConfiguration::Up) {
      s2 = -s2;
    }
    
    // calculate Theta2
    S.Theta2 = atan2(s2, c2);
    
    // calculate coefficients to solve for Theta1
    K1 = UI.L1 + UI.L2 * c2;
    K2 = UI.L2 * s2;
    
    // calculate Theta1
    S.Theta1 = atan2(z, r) - atan2(K2, K1);

    return S;
  }

  /*===========================================================================
  * Method: Computes both elbow up and down solutions using the Compute()
  * method. Stores solution corresponding to the user specified elbow
  * configuration if valid. Otherwise stores the other solution. If no
  * solution is valid NULL is stored.
  * Arguments: None.
  * Returns: None. 
  */
  void JointAngles::Execute() {

    Solution ElbowUp = Compute(ElbowConfiguration::Up);
    Solution ElbowDown = Compute(ElbowConfiguration::Down);

    switch (UI.Position) {
      
      case ElbowConfiguration::Up:
        if (IsValid(ElbowUp)) {
          S.Theta0 = ElbowUp.Theta0;
          S.Theta1 = ElbowUp.Theta1;
          S.Theta2 = ElbowUp.Theta2;
        } else if (IsValid(ElbowDown)) {
          S.Theta0 = ElbowDown.Theta0;
          S.Theta1 = ElbowDown.Theta1;
          S.Theta2 = ElbowDown.Theta2;
        } else {
          S.Theta1 = NAN;
          S.Theta2 = NAN;
        }
        break;

      case ElbowConfiguration::Down:
        if (IsValid(ElbowUp)) {
          S.Theta0 = ElbowUp.Theta0;
          S.Theta1 = ElbowUp.Theta1;
          S.Theta2 = ElbowUp.Theta2;
        } else if (IsValid(ElbowDown)) {
          S.Theta0 = ElbowDown.Theta0;
          S.Theta1 = ElbowDown.Theta1;
          S.Theta2 = ElbowDown.Theta2;
        } else {
          S.Theta1 = NAN;
          S.Theta2 = NAN;
        }
    }

    std::cout << ElbowUp.Theta0 << ", " << ElbowUp.Theta1 << ", " << ElbowUp.Theta2 << std::endl;
    std::cout << ElbowDown.Theta0 << ", " << ElbowDown.Theta1 << ", " << ElbowDown.Theta2 << std::endl;
    std::cout << S.Theta0 << ", " << S.Theta1 << ", " << S.Theta2 << std::endl;
  }
};