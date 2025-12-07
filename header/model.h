#ifndef MODEL_H
#define MODEL_H
#define _USE_MATH_DEFINES
#include <cmath>

// forward declaration of Model class (so WorkspaceConstraints can use model)
class Model;

// Encodes the elbow up configuration as "Up" and elbow down as "Down".
enum class ElbowConfiguration {
    Up,
    Down
};

// Stores the parameters used in the model.
struct Parameters {
  double Xe = 2;
  double Ye = 0;
  double Ze = 2;
  float SimTime = 5;
  double L1 = 2;
  double L2 = 1.5;
  ElbowConfiguration Position = ElbowConfiguration::Up;
};

// Stores the planar constraints of the model.
struct WorkspaceConstraints {
  double OuterRadius = 0;
  double InnerRadius = 0;
  double MaxTheta1 = M_PI;
  double MinTheta1 = 0;

  WorkspaceConstraints() = default;

  WorkspaceConstraints(Model &model);
};

// Stores the solution of joint angles. (Change in joint angles to achieve
// desired end-effector position)
struct Solution {
  double Theta1 = 0;
  double Theta2 = 0;
  double Theta0 = 0;
};

// Stores data about the model, including the joint angles solution.
class Model {
  private: 
    Parameters P;
    WorkspaceConstraints WC;
    Solution S;
  
  public:
    // Gets the model parameters.
    Parameters& GetParameters();

    // Gets the workspace constraints.
    WorkspaceConstraints& GetConstraints();

    // Gets the joint angles solution.
    Solution& GetSolution();
};

#endif