#include "../header/model.h" // Ensure path matches your folder structure
#include <cmath>
#include <algorithm>

/*===========================================================================
* Method: Gets the parameters of the model.
* Arguments: None.
* Returns: Parameters (struct).
*/
Parameters& Model::GetParameters() {
    return P;
}

/*===========================================================================
* Method: Gets the workspace constraints of the model.
* Arguments: None.
* Returns: Workspace constraints (struct).
*/
WorkspaceConstraints& Model::GetConstraints() {
    return WC;
}

/*===========================================================================
* Method: Gets the resulting solution given the model.
* Arguments: None.
* Returns: Solution (struct).
*/
Solution& Model::GetSolution() {
    return S;
}

/*===========================================================================
* Method: Defines the outer and inner radial constraints. (Planar)
* Arguments: None.
* Returns: None.
*/
WorkspaceConstraints::WorkspaceConstraints(Model &model) {
    Parameters &P = model.GetParameters();
    OuterRadius = P.L1 + P.L2;
    // Use abs to ensure radius is never negative
    InnerRadius = std::abs(P.L1 - P.L2); 
}