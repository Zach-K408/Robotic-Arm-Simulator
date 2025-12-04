#ifndef INVERSE_KINEMATICS
#define INVERSE_KINEMATICS

/*********************************** INCLUDES ********************************/
#include "../header/model.h"

/******************************* CLASS DEFINITIONS ***************************/
namespace InverseKinematics {

  class Workspace {
    private:
      Model &model;
      Parameters &P = model.GetParameters();
      WorkspaceConstraints &WC = model.GetConstraints();
      bool IsReachable;
      double DistanceXYZ;
      double DistanceXZ;

    public:
      
      // Creates Workspace object and intializes member variables.
      Workspace(Model &m) : model(m) {};
      
      // Stores distance to end-effector from origin (base).
      void Distance();

      // Verifies whether the end-effector position is within workspace.
      bool Validate();

      // Gets distance to end-effector projected onto XZ plane.
      double GetDistance();
  };
  
  class JointAngles {
    private:
      Model &model;
      Parameters &P = model.GetParameters();
      WorkspaceConstraints &WC = model.GetConstraints();
      Solution &S = model.GetSolution();
      double K1, K2;
    
    public:
      // Creates JointAngles object and intializes member variables.
      JointAngles(Model &m);
      
      // Checks if Theta1 is within range of workspace.
      bool IsValid(Solution &J);
      
      // Computes joint angles Theta1 and Theta2.
      Solution Compute(ElbowConfiguration E);

      // Computes both elbow up and down solutions using the Compute() method.
      void Execute();
  };
};

#endif
