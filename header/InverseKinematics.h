#ifndef INVERSE_KINEMATICS
#define INVERSE_KINEMATICS

#include "DataModel.h"

namespace InverseKinematics {

  class Workspace {
    private:
      WorkspaceConstraints WC;
      bool IsReachable;
      double EndEffector;

    public:
      UserInput UI;
      Workspace();
      
      /*===========================================================================
      * Method: Stores length of position vector from the origin to the 
      * end-effector.
      * Arguments: None.
      * Returns: None. 
      */
      void PositionLength();

      /*===========================================================================
      * Method: Checks if end-effector position is within workspace.
      * Arguments: None.
      * Returns: 0 if reachable, otherwise 1 (Bool). 
      */
      bool Validate();
  };
  
  class JointAngles {
    private:
      
      WorkspaceConstraints WC;
      double K1 = 0.0, K2 = 0.0;
    
    public:
      UserInput UI;
      Solution S;
      
      // default constructor
      JointAngles();
      
      /*===========================================================================
      * Method: Checks if Theta1 is within range of workspace.
      * Arguments: Joint angles (Struct).
      * Returns: 0 if valid, otherwise 1 (Bool). 
      */
      bool IsValid(Solution &S);
      
      /*===========================================================================
      * Method: Computes joint angles Theta1 and Theta2.
      * Arguments: Elbow configuration (Enum).
      * Returns: Theta1 and Theta2 (Struct). 
      */
      Solution Compute(enum ElbowConfiguration Position);

      /*===========================================================================
      * Method: Computes both elbow up and down solutions using the Compute()
      * method. Stores solution corresponding to the user specified elbow
      * configuration if valid. Otherwise stores the other solution. If no
      * solution is valid NULL is stored.
      * Arguments: None.
      * Returns: None. 
      */
      void Execute();
  };
};

#endif
