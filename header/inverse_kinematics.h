#ifndef INVERSE_KINEMATICS
#define INVERSE_KINEMATICS

#include "../header/data_model.h"

namespace InverseKinematics {

  class Workspace {
    private:
      UserInput UI;
      WorkspaceConstraints WC;
      bool IsReachable;
      double EndEffector;
      double LengthXZ;

    public:
      
      // Default constructor
      Workspace();
      
      // Stores length of position vector from the origin to the end-effector.
      void PositionLength();

      // Checks if end-effector position is within workspace.
      bool Validate();

      // Getter function.
      double GetLength();
  };
  
  class JointAngles {
    private:
      UserInput UI;
      WorkspaceConstraints WC;
      Solution S;
      double K1, K2;
    
    public:
      // default constructor
      JointAngles();
      
      // Checks if Theta1 is within range of workspace.
      bool IsValid(Solution &S);
      
      // Computes joint angles Theta1 and Theta2.
      Solution Compute(enum ElbowConfiguration Position);

      // Computes both elbow up and down solutions using the Compute() method.
      void Execute();
  };
};

#endif
