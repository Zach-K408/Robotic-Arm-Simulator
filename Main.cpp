/******************************************************************************
* File: Main.cpp
* Purpose: Execute the robotic arm simulation.
* Description: Creates the model instance and starts the GUI. Once the "Start
* Simulation" button is pressed the inverse kinematic, trajectory
* generation modules are executed and the simulation window will appear.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "GUI.h"
#include "Model.h"
#include "InverseKinematics.h"

/********************************* FUNCTION DEFINITIONS **********************/

/*=============================================================================
* Function: Executes main routine.
* Arguments: None.
* Returns: O on success and 1 on failure (int).
*/
int main() {

    // Instantiate model class
    Model model;

    // Run user input window
    RunGUI(model);

    // Run inverse kinematics solver
    InverseKinematics::JointAngles J(model);
    J.Execute();

    return 0;
}