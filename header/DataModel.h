#ifndef DATA_MODEL_H
#define DATA_MODEL_H

#include <cmath>
#define _USE_MATH_DEFINES

enum class ElbowConfiguration {
    Up,
    Down
};

struct UserInput {
  double Xe;
  double Ye; //This is the vertical axis
  double Ze;  
  double L0;
  double L1;
  double L2;
  ElbowConfiguration Position = ElbowConfiguration::Up;
};

struct WorkspaceConstraints {
  double OuterRadius = 0;
  double InnerRadius = 0;
  double MaxTheta1 = M_PI;
  double MinTheta1 = 0;

  void Update(const UserInput &UI){
    OuterRadius = UI.L1 + UI.L2;
    InnerRadius = std::abs(UI.L1 - UI.L2);
  }
};

struct Solution {
  double Theta0 = 0;
  double Theta1 = 0;
  double Theta2 = 0;
};

#endif