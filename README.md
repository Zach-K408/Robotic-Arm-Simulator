# Inverse Kinematics Solver

## About the Program
This program solves the joint angles of a two-link RR mechanism for a desired end-effector position in 3D space using a closed-form algebraic solution. The mechanism is allowed to rotate about the vertical base-aligned Y-axis, while each revolute joint is constrained to rotate only about an axis perpendicular to the plane defined by the two links.

The workspace class defines the reachable X,Y,Z positions of the end-effector, as defined in figure #. The inverse kinematics class verifies whether the computed joint angles place the mechanism outside this workspace, evaluates both possible solutions (elbow-up and elbow-down), and stores the user-requested configuration only if it is valid.

Note: It is assumed that link 1 (L1) is greater than link 2 (L2) or else the second link can collide with the base.





