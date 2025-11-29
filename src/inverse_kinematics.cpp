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
#include "../header/data_model.h"
#include "../header/inverse_kinematics.h"

#define NULL __null

/******************************* OBJECT DEFINITIONS **************************/

namespace InverseKinematics {
  
  /*===========================================================================
  * Constructor: Default constructor. 
  * end-effector.
  * Arguments: None.
  * Returns: None. 
  */
  Workspace::Workspace() : UI(), WC(UI), IsReachable(true), EndEffector(0.0),
                           LengthXZ(0.0) {}

  /*===========================================================================
  * Method: Stores length of position vector from the origin to the 
  * end-effector.
  * Arguments: None.
  * Returns: None. 
  */
  void Workspace::PositionLength() {

    // Distance of end-effector projected onto XZ plane.
    LengthXZ = sqrt(pow(UI.Xe, 2) + pow(UI.Ze, 2));

    // Distance of end-effector in XYZ.
    EndEffector = sqrt(pow(UI.Xe, 2) + pow(UI.Ye, 2) + pow(UI.Ze, 2));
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
  * Method: Getter function.
  * Arguments: None.
  * Returns: Length of vector point to end-effector position projected onto XY
  *          plane (double). 
  */
  double Workspace::GetLength() {
    return LengthXZ;
  }
  
  /*===========================================================================
  * Constructor: Default constructor. 
  * end-effector.
  * Arguments: None.
  * Returns: None. 
  */
  JointAngles::JointAngles() : UI(), WC(UI), S(), K1(0.0), K2(0.0) {}

  /*===========================================================================
  * Method: Checks if Theta1 is within range of workspace.
  * Arguments: Joint angles (Struct).
  * Returns: 0 if valid, otherwise 1 (Bool). 
  */
  bool JointAngles::IsValid(Solution &S) {
    if (S.Theta1 < WC.MinTheta1) {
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
    Workspace W;
    W.PositionLength();
    
    // calcuate cos(Theta2)
    double c2 = (pow(W.GetLength(), 2) + pow(UI.Ye, 2) - pow(UI.L1, 2) - pow(UI.L2, 2)) / 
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
    S.Theta1 = atan2(UI.Ye, W.GetLength()) - atan2(K2, K1);

    // calculate Theta0 angle about vertical axis
    if (std::abs(UI.Xe) < 1e-9 && std::abs(UI.Ze) < 1e-9) {
        S.Theta0 = 0.0;
    } else {
        S.Theta0 = atan2(UI.Ze, UI.Xe);
    }    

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
          S.Theta1 = ElbowUp.Theta1;
          S.Theta2 = ElbowUp.Theta2;
          S.Theta0 = ElbowUp.Theta0;
        } else if (IsValid(ElbowDown)) {
          S.Theta1 = ElbowDown.Theta1;
          S.Theta2 = ElbowDown.Theta2;
          S.Theta0 = ElbowDown.Theta0;
        } else {
          S.Theta1 = NAN;
          S.Theta2 = NAN;
          S.Theta0 = NAN;
        }
        break;

      case ElbowConfiguration::Down:
        if (IsValid(ElbowUp)) {
          S.Theta1 = ElbowUp.Theta1;
          S.Theta2 = ElbowUp.Theta2;
          S.Theta0 = ElbowUp.Theta0;
        } else if (IsValid(ElbowDown)) {
          S.Theta1 = ElbowDown.Theta1;
          S.Theta2 = ElbowDown.Theta2;
          S.Theta0 = ElbowDown.Theta0;
        } else {
          S.Theta1 = NAN;
          S.Theta2 = NAN;
          S.Theta0 = NAN;
        }
    }

    std::cout << ElbowUp.Theta1 << ", " << ElbowUp.Theta2 << ", " << ElbowUp.Theta0 << std::endl;
    std::cout << ElbowDown.Theta1 << ", " << ElbowDown.Theta2 << ", " << ElbowDown.Theta0<< std::endl;
    std::cout << S.Theta1 << ", " << S.Theta2 << ", " << S.Theta0 << std::endl;
  }
}