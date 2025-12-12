#include "GUI.h"
#include "Model.h"
#include "InverseKinematics.h"

int main() {

    // Instantiate model class (only instantiate once)
    Model model;

    // Run user input window
    RunGUI(model);

    // Run inverse kinematics solver
    InverseKinematics::JointAngles J(model);
    J.Execute();

    return 0;
}