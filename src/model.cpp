#include "Model.h" // Ensure path matches your folder structure
#include <cmath>
#include <algorithm>

/*===========================================================================
* Method:       Gets the parameters of the model.
* Arguments:    None.
* Returns:      Parameters (struct).
*/
Parameters& Model::GetParameters() {
    return P;
}

/*===========================================================================
* Method:       Sets the model parameters.
*/
void Model::SetParameters(Parameters &NewP) {
    P = NewP;
    UpdateConstraints(); // Update L1/L2 math if params change
}

/*===========================================================================
* Method:       Gets the workspace constraints of the model.
* Arguments:    None.
* Returns:      Workspace constraints (struct).
*/
WorkspaceConstraints& Model::GetConstraints() {
    return WC;
}

/*===========================================================================
* Method:       Defines the outer and inner radial constraints.
*/
void Model::UpdateConstraints() {
    // Calculates the constraints based on L1 and L2
    WC.OuterRadius = P.L1 + P.L2;
    WC.InnerRadius = std::abs(P.L1 - P.L2); 
}

/*===========================================================================
* Method: Gets the resulting solution given the model.
*/
Solution& Model::GetSolution() {
    return S;
}

/*===========================================================================
* Method: Sets the joint angles solution.
* (REQUIRED because it is declared in Model.h and used in InverseKinematics)
*/
void Model::SetSolution(Solution &NewS) {
    S = NewS;
}