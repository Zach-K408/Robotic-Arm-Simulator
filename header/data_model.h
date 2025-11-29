#ifndef DATA_MODEL_H
#define DATA_MODEL_H

#include <cmath>
#define _USE_MATH_DEFINES

enum class ElbowConfiguration {
    Up,
    Down
};

struct UserInput {
  double Xe = 2; 
  double Ze = 0;

  // Vertical Axis
  double Ye = 2;
  double L1 = 2;
  double L2 = 1.5;
  ElbowConfiguration Position = ElbowConfiguration::Up;
};

struct WorkspaceConstraints {
  double OuterRadius = 0;
  double InnerRadius = 0;
  double MaxTheta1 = M_PI;
  double MinTheta1 = 0;

  WorkspaceConstraints(UserInput &UI) {
    OuterRadius = UI.L1 + UI.L2;
    InnerRadius = UI.L1 - UI.L2;
  }
};

struct Solution {
  double Theta1 = 0;
  double Theta2 = 0;
  double Theta0 = 0;
};

#endif