/******************************************************************************
* File: Model.cpp
* Purpose: Stores and manages the model data of the robotic arm.
* Description: The model class serves as the central interface for accessing
* data used in other modules (i.e. InverseKinematics.cpp and Trajectory.cpp).
* It encapsulates model information such as the system parameters, 
* joint angles, and workspace constraints. 
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "Model.h"

/******************************* CLASS DEFINITIONS ***************************/

/*===========================================================================
* Method: Gets the parameters of the model.
* Arguments: None.
* Returns: Parameters (struct).
*/
Parameters& Model::GetParameters() {
  return P;
}

/*===========================================================================
* Method: Sets the parameters stored in the model.
* Arguments: New parameters (struct)
* Returns: None.
*/
void Model::SetParameters(Parameters &NewP) {
  P = NewP;
}

/*===========================================================================
* Method: Updates the workspace constraints of the model.
* Arguments: None.
* Returns: None.
*/
void Model::UpdateConstraints() {
  
  // Update workspace constraints everytime GetConstraints() is called to 
  // ensure that they are consistent with current parameters.
  WC.OuterRadius = P.L1 + P.L2;
  WC.InnerRadius = P.L1 - P.L2;
}

/*===========================================================================
* Method: Gets the workspace constraints of the model.
* Arguments: None.
* Returns: Parameter dependent workspace constraints (struct).
*/
WorkspaceConstraints& Model::GetConstraints() {
  UpdateConstraints();
  return WC;
}

/*===========================================================================
* Method: Gets the resulting solution stored in the model.
* Arguments: None.
* Returns: Solution (struct).
*/
Solution& Model::GetSolution() {
  return S;
}

/*===========================================================================
* Method: Sets the solution stored in the model.
* Arguments: New Solution (struct).
* Returns: None.
*/
void Model::SetSolution(Solution &NewS) {
  S = NewS;
}

/*===========================================================================
* Method: Defines the outer and inner radial constraints. (Planar)
* Arguments: None.
* Returns: Solution (struct).

WorkspaceConstraints::WorkspaceConstraints(Parameters &P) {
  OuterRadius = P.L1 + P.L2;
  InnerRadius = P.L1 - P.L2;
}
*/