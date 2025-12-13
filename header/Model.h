#ifndef MODEL_H
#define MODEL_H

/*********************************** INCLUDES ********************************/
#include <cmath>
#include <math.h>
#define _USE_MATH_DEFINES

/******************************* CLASS DEFINITIONS ***************************/

// Encodes the elbow up configuration as "Up" and elbow down as "Down".
enum class ElbowConfiguration {
  Up,
  Down
};

// Stores the parameters used in the model.
struct Parameters {
  double Xe = 3;
  double Ye = 0;
  double Ze = 0;
  double Xs = 0;
  double Ys = 3;
  double Zs = 0;
  double L1 = 2;
  double L2 = 1;
  double L0 = 0;
  float SimTime = 3.0;
  ElbowConfiguration Position = ElbowConfiguration::Up;
};

// Stores the workspace constraints of the model.
struct WorkspaceConstraints {
  double OuterRadius = 0;
  double InnerRadius = 0;
  double MaxTheta1 = M_PI;
  double MinTheta1 = 0;

  WorkspaceConstraints() = default;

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
  WorkspaceConstraints WC;
  
  public:

    // Gets the model parameters.
    Parameters& GetParameters();

    // Sets the model parameters.
    void SetParameters(Parameters &NewP);

    // Updates the workspace constraints.
    void UpdateConstraints();

    // Gets the workspace constraints.
    WorkspaceConstraints& GetConstraints();

    // Gets the joint angles solution.
    Solution& GetSolution();

    // Sets the joint angles solution.
    void SetSolution(Solution &NewS);
};

#endif