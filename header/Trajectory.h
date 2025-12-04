/******************************************************************************
* File: Trajectory.h
* Purpose: Trajectory generation for robotic joints.
* Description: Generates smooth paths between two configurations using 
* cubic polynomial interpolation.
******************************************************************************/

#pragma once

/*********************************** INCLUDES ********************************/
#include <vector>
#include "Utils.h"   // Includes ArmConfig difinition

/******************************* OBJECT DEFINITIONS **************************/
namespace Mech524   {
    namespace Math      {

        //Single point in time along the trajectory containing kinematics data
        struct TrajectoryPoint {
            double Time;
            ArmConfig Position;         // Postion (Joint angles)
            ArmConfig Velocity;         // Velocity (dQ/dt)
            ArmConfig Acceleration;     // Acceleration (d^2Q/dt^2)
        };

        // Coefficients for the cubic polynomial equation
        struct CubicCoefficients {
            double a2;
            double a3;
            double q0;
        };

        // Class for generating smooth motion profiles
        class TrajectoryGenerator{
            public:
            /*===========================================================================
            * Method: Generates a full trajectory between start and end configurations.
            * Arguments: Start Config, End Config, Total Time (T), Time Step (dt).
            * Returns: A vector of TrajectoryPoints. 
            */
            std::vector<TrajectoryPoint> GenerateTrajectory(
                const ArmConfig& StartConfig,   // Inital angle joints of arm
                const ArmConfig& EndConfig,     // Final angle joint of arm
                double T,                       // Total time of trajectory [seconds]
                double dt                       // time step or sampling rate [0.01 for 100hz]
            );  

        private:
            /*===========================================================================
            * Method: Calculates polynomial coefficients (a2, a3) for a single joint.
            * Arguments: Initial position (q0), Final possition (qf), Duration (T).
            * Returns: CubicCoefficients struct. 
            */
            CubicCoefficients CalculateCoefficients(double q0, double qf, double T);
            /*===========================================================================
            * Method: Evaluates position q(t) using cubic coefficients.
            * Arguments: Coefficients, Total Time (T), Current Time (t).
            * Returns: Position value (double). 
            */
            double CubicPosition(const CubicCoefficients& Coeffs, double T, double t);
            /*===========================================================================
            * Method: Evaluates velocity v(t) = dq/dt.
            * Arguments: Coefficients, Total Time (T), Current Time (t).
            * Returns: Velocity value (double). 
            */
            double CubicVelocity(const CubicCoefficients& Coeffs, double T, double t);
            /*===========================================================================
            * Method: Evaluates acceleration a(t) = d^2q/dt^2.
            * Arguments: Coefficients, Total Time (T), Current Time (t).
            * Returns: Acceleration value (double). 
            */
            double CubicAcceleration(const CubicCoefficients& Coeffs, double T, double t);
        };   

    }   // namespace Math
}   // namespace Mech524