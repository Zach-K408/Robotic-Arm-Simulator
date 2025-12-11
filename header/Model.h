#ifndef MODEL_H
#define MODEL_H

#define _USE_MATH_DEFINES

/*********************************** INCLUDES ********************************/
#include <cmath>

/******************************* CLASS DEFINITIONS ***************************/

// forward declaration (so WorkspaceConstraints can use model)
class Model;

// Encodes the elbow up configuration as "Up" and elbow down as "Down".
enum class ElbowConfiguration {
    Up,
    Down
};

// Stores the parameters used in the model.
struct Parameters {
    double Xe = 0;
    double Ye = 2; // Vertical axis
    double Ze = 0;
    double L0 = 0; 
    double L1 = 1;
    double L2 = 1;
    float SimTime = 5.0;
    ElbowConfiguration Position = ElbowConfiguration::Up;
};

// Stores the workspace constraints of the model.
struct WorkspaceConstraints {
    double OuterRadius;
    double InnerRadius;
    double MaxTheta1 = M_PI;
    double MinTheta1 = 0;

    WorkspaceConstraints() = default;
    
    // Declaration for the constructor defined in Model.cpp
    WorkspaceConstraints(Model &model);

  WorkspaceConstraints(Parameters &P);
};

// Stores the solution of the joint angles.
struct Solution {
    double Theta0 = 0;
    double Theta1 = 0;
    double Theta2 = 0;
};

// Stores data about the model.
class Model {
private: 
    Parameters P;
    Solution S;
  
  public:

    // Gets the model parameters.
    Parameters& GetParameters();

    // Sets the model parameters.
    void SetParameters(Parameters &NewP);

    // Gets the workspace constraints.
    WorkspaceConstraints GetConstraints();

    // Gets the joint angles solution.
    Solution& GetSolution();

    // Sets the joint angles solution.
    void SetSolution(Solution &NewS);
};

#endif