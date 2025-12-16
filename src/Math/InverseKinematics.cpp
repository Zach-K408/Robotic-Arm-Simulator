/******************************************************************************
* File: InverseKinematics.cpp
* Purpose: Computes the joint angles of a 3D planar RR mechanism given the 
* desired end-effector position.
* Description: Verifies that the given end-effector position is reachable 
* within the defined workspace, then computes both inverse kinematic solutions
* and stores the joint angle solution corresponding to the specified elbow 
* configuration to the model instance (only if elbow configuration is valid).
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "Model.h"
#include "InverseKinematics.h"
#include <cmath>
#include <algorithm>
#define NULL __null

/******************************* CLASS DEFINITIONS ***************************/
namespace InverseKinematics {
  
  /*===========================================================================
  * Constructor: Creates Workspace object and intializes member variables. 
  * Arguments: model instance (Model).
  * Returns: None. 
  */
  Workspace::Workspace(Model &m) : model(m), P(m.GetParameters()), 
                                   WC(m.GetConstraints()),
                                   IsReachable(true),
                                   DistanceXYZ(0.0), DistanceXZ(0.0) {}

  /*===========================================================================
  * Method: Stores the distance to the end-effector projected onto the XZ plane
  * and in XYZ space.
  * Arguments: None.
  * Returns: None. 
  */
  void Workspace::Distance() {

    // Distance to end-effector projected onto XZ plane.
    DistanceXZ = sqrt(pow(P.Xe, 2) + pow(P.Ze, 2));

    // Distance to end-effector in XYZ space.
    DistanceXYZ = sqrt(pow(P.Xe, 2) + pow(P.Ye, 2) + pow(P.Ze, 2));
  }

  /*===========================================================================
  * Method: Verifies whether the end-effector position is within the reachable 
  * workspace.
  * Arguments: None.
  * Returns: 0 if reachable, otherwise 1 (Bool). 
  */
  bool Workspace::Validate() {

    // Ensure IsReachable is intially set to true.
    IsReachable = true;

    // Update workspace constraints
    model.UpdateConstraints();
    
    if (DistanceXYZ > WC.OuterRadius) {

      // Selected position is too far and outside workspace.
      IsReachable = false;
    }

    if (DistanceXYZ < WC.InnerRadius) {

      // Selected position is too close and outside workspace.
      IsReachable = false;
    }
    return IsReachable;
  }
  
  /*===========================================================================
  * Method: Gets the distance to end-effector projected onto the XZ plane.
  * Arguments: None.
  * Returns: Distance (double). 
  */
  double Workspace::GetDistanceXZ() {
    return DistanceXZ;
  }

  /*===========================================================================
  * Method: Gets the distance to end-effector in XYZ space.
  * Arguments: None.
  * Returns: Distance (double). 
  */
  double Workspace::GetDistanceXYZ() {
    return DistanceXYZ;
  }
  
  /*===========================================================================
  * Constructor: Creates JointAngles object and intializes member variables.
  * Arguments: model instance (Model).
  * Returns: None. 
  */
  JointAngles::JointAngles(Model &m) : model(m), P(m.GetParameters()), 
                                       WC(m.GetConstraints()),
                                       S(m.GetSolution()), K1(0.0), K2(0.0) {}

  /*===========================================================================
  * Method: Checks if Theta1 is within range of workspace or contains NAN 
  * values.
  * Arguments: Joint angles (Struct).
  * Returns: 0 if valid, otherwise 1 (Bool). 
  */
  bool JointAngles::IsValid(Solution &J) {

    // Update workspace constraints
    model.UpdateConstraints();

    if (J.Theta1 < WC.MinTheta1) {
      return false;
    }

    if (J.Theta1 > WC.MaxTheta1) {
      return false;
    }
    
    if (J.Theta1 == NAN) {
      return false;
    }
    return true;
  }
  
  /*===========================================================================
  * Method: Computes joint angles Theta0, Theta1, and Theta2. Note: Theta0 is
  * about the base, Theta1 corresponds to linkage 1, and Theta2 corresponds to 
  * linkage 2.
  * Arguments: Elbow configuration (Enum).
  * Returns: Theta0, Theta1, and Theta2 (Struct). 
  */
  Solution JointAngles::Compute(ElbowConfiguration E) {
    model.UpdateConstraints();
    Workspace W(model);
    W.Distance();
    
    // Calcuate cos(Theta2).
    double c2 = (pow(W.GetDistanceXZ(), 2) + pow(P.Ye, 2) - pow(P.L1, 2) - 
                 pow(P.L2, 2)) / (2 * P.L1 * P.L2);

    // If cos(Theta2) is outside the range -1 to 1 due to numerical error,
    // clamp to 1 or -1 for numerical stability.
    c2 = std::clamp(c2, -1.0, 1.0);

    // Calcuate sin(Theta2).
    double s2 = sqrt((1 - pow(c2, 2)));
    
    // Computed solution based on given elbow configuration. 
    if (E == ElbowConfiguration::Up) {
      s2 = -s2;
    }
    
    // Calculate Theta2.
    S.Theta2 = atan2(s2, c2);
    
    // Calculate coefficients to solve for Theta1.
    K1 = P.L1 + P.L2 * c2;
    K2 = P.L2 * s2;
    
    // Calculate Theta1.
    S.Theta1 = atan2(P.Ye, W.GetDistanceXZ()) - atan2(K2, K1);

    // Calculate Theta0.
    if (std::abs(P.Xe) < 1e-9 && std::abs(P.Ze) < 1e-9) {
        S.Theta0 = 0.0;
    } else {
        S.Theta0 = atan2(P.Ze, P.Xe);
    }    
    return S;
  }

  /*===========================================================================
  * Method: Computes both elbow up and down solutions using the Compute()
  * method. Stores solution corresponding to the user specified elbow
  * configuration if valid. Otherwise, stores the complimentary solution. And,
  * if no solution is valid NULL is stored.
  * Arguments: None.
  * Returns: None. 
  */
  void JointAngles::Execute() {
    Solution ElbowUp = Compute(ElbowConfiguration::Up);
    Solution ElbowDown = Compute(ElbowConfiguration::Down);

    switch (P.Position) {
      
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
  }
}