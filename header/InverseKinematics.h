#ifndef INVERSE_KINEMATICS_H
#define INVERSE_KINEMATICS_H

/*********************************** INCLUDES ********************************/
#include "Model.h"

/******************************* CLASS DEFINITIONS ***************************/
namespace InverseKinematics {
  class Workspace {
    private:
      Model &model;
      Parameters &P;
      WorkspaceConstraints &WC;
      bool IsReachable;
      double DistanceXYZ;
      double DistanceXZ;

    public:
      
      // Creates Workspace object and intializes member variables.
      Workspace(Model &m);
      
      // Stores distance to end-effector from origin (base).
      void Distance();

      // Verifies whether the end-effector position is within workspace.
      bool Validate();

      // Gets the distance to end-effector projected onto XZ plane.
      double GetDistanceXZ();

      // Gets the distance to end-effector in XYZ space.
      double GetDistanceXYZ();
  };
  
  class JointAngles {
    private:
      Model &model;
      Parameters &P;
      WorkspaceConstraints &WC;
      Solution &S;
      double K1, K2;
    
    public:
      // Creates JointAngles object and intializes member variables.
      JointAngles(Model &m);
      
      // Checks if Theta1 is within range of workspace.
      bool IsValid(Solution &J);
      
      // Computes joint angles Theta0, Theta1, and Theta2.
      Solution Compute(ElbowConfiguration E);

      // Computes both the elbow up and down solutions using the Compute()
      // method.
      void Execute();
  };
}

#endif
