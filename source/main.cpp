#include <iostream>
#include <iomanip>
#include "data_model.h"
#include "inverse_kinematics.h"

/********************************* FUNCTION DEFINITIONS **********************/
 struct Target { 
        double x, y, z; 
        std::string name;
    };

int main() {
    InverseKinematics::JointAngles Robot;

    //Robot dimensions
    Robot.UI.L1 = 1.0;  // Length of Link 1
    Robot.UI.L2 = 1.0;  // Length of Link 2
    Robot.UI.L0 = 0.15; // Base Height offset

    Target tests[] = {
        { 1.0,  0.0, 0.15,  "test 1"},
        { 0.0,  1.0, -0.15, "test 2"},
        { 1.0,  0.0, 1.15,  "test 3"},
    };
    
    std::cout << std::fixed << std::setprecision(2);

    for (const auto& t : tests) {
        std::cout << "--> Testing: " << t.name << std::endl;
        std::cout << "Target: \n[" << t.x << ", " << t.y << ", " << t.z << "]" << std::endl;

        Robot.UI.Xe = t.x;
        Robot.UI.Ye = t.y;
        Robot.UI.Ze = t.z;

        Robot.Execute();
        std::cout << t.name << " done" << std::endl;
    }
    return 0;
}