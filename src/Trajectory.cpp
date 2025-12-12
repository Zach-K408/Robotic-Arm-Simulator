/******************************************************************************
* File: Trajectory.cpp
* Purpose: Implementation of cubic trajectory generation.
* Description: Calculates coefficients and evaluates cubic polynomials for 
* smooth robotic joint motion.
******************************************************************************/

/*********************************** INCLUDES ********************************/
#include "Trajectory.h"
#include <cmath>
#include <iostream>

/******************************* IMPLEMENTATION ******************************/
namespace Mech524   {
    namespace Math      {

        /*===========================================================================
        * Method: Calculates polynomial coefficients (a2, a3).
        * Description: Solves the system of equations for a cubic polynomial 
        * assuming zero initial and final velocity.
        * Arguments: q0 (Start), qf (End), T (Duration).
        * Returns: CubicCoefficients struct. 
        */
        CubicCoefficients TrajectoryGenerator::CalculateCoefficients(double q0, double qf, double T) {
            CubicCoefficients Coeffs;
            
            double Delta_q = qf - q0;
            double T_squared = T * T;
            double T_cubed = T_squared * T;
            
            Coeffs.q0 = q0;

            Coeffs.a2 = (3.0 * Delta_q) / T_squared;
            Coeffs.a3 = (-2.0 * Delta_q) / T_cubed;
            
            return Coeffs;
        }

        /*===========================================================================
        * Method: Evaluates position: q(t) = q0 + a2*t^2 + a3*t^3.
        * Arguments: Coeffs, Total Time T, Current Time t.
        * Returns: Joint position. 
        */
        double TrajectoryGenerator::CubicPosition(const CubicCoefficients& Coeffs, double T, double t){
            if (t < 0.0) return Coeffs.q0;
            if (t >= T) return Coeffs.q0 + (Coeffs.a2 * T * T) + (Coeffs.a3 * T * T * T);
            
            return Coeffs.q0 + Coeffs.a2 * std::pow(t, 2) + Coeffs.a3 * std::pow(t, 3);
        }

        /*===========================================================================
        * Method: Evaluates velocity: v(t) = 2*a2*t + 3*a3*t^2.
        * Arguments: Coeffs, Total Time T, Current Time t.
        * Returns: Joint velocity. 
        */
        double TrajectoryGenerator::CubicVelocity(const CubicCoefficients& Coeffs, double T, double t) {
            if (t < 0.0 || t >= T) return 0.0;

            return 2.0 * Coeffs.a2 * t + 3.0 * Coeffs.a3 * std::pow(t, 2);
        }

        /*===========================================================================
        * Method: Evaluates acceleration: a(t) = 2*a2 + 6*a3*t.
        * Arguments: Coeffs, Total Time T, Current Time t.
        * Returns: Joint acceleration. 
        */
        double TrajectoryGenerator::CubicAcceleration(const CubicCoefficients& Coeffs, double T, double t) {
            if (t < 0.0 || t > T) return 0.0; 

            return 2.0 * Coeffs.a2 + 6.0 * Coeffs.a3 * t;
        }
        
        /*===========================================================================
        * Method: GenerateTrajectory.
        * Description: Creates a time-series vector of joint states by iterating
        * through time steps dt from 0 to T.
        * Arguments: StartConfig, EndConfig, Duration T, Step dt.
        * Returns: Vector of TrajectoryPoint. 
        */
        std::vector<TrajectoryPoint> TrajectoryGenerator::GenerateTrajectory(
            const ArmConfig& StartConfig, 
            const ArmConfig& EndConfig, 
            double T, 
            double dt) 
        {
            std::vector<TrajectoryPoint> Trajectory;
            int NumSteps = static_cast<int>(T / dt) + 1;
            
            for (int i= 0; i < NumSteps; ++i){
                double t = i * dt;
                if (t > T) t = T;

                TrajectoryPoint Point;
                Point.Time = t;

                for (int j = 0; j < NumJoints; ++j) {          // NumJoints from Utils.h
                    double q0 = StartConfig.JointAngles[j];
                    double qf = EndConfig.JointAngles[j];

                    //Calculating coefficients
                    CubicCoefficients Coeffs = CalculateCoefficients(q0, qf, T);
                    Point.Position.JointAngles[j] = CubicPosition(Coeffs, T, t);
                    Point.Velocity.JointAngles[j] = CubicVelocity(Coeffs, T, t);
                    Point.Acceleration.JointAngles[j] = CubicAcceleration(Coeffs, T, t);
                }
                Trajectory.push_back(Point);
            }
            return Trajectory;
        }
    } // namespace Math
} // namespace MECH524